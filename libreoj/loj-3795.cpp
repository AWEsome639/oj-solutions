// LOJ #3795 (API id 42001)  "ZJOI2008" Knight
//
// Problem.  n knights; knight i has weight w[i] and hates exactly one other
// knight h[i] != i.  Choose a set S such that no hated pair has both ends in
// S; the hate relation is a conflict and is symmetric, so this is a maximum
// weight independent set on the undirected graph with edges {i, h[i]}.
//
// Model.  The n directed edges i -> h[i] form a functional graph (every node
// has out-degree 1).  In a weak component with m nodes there are exactly m
// edges, so the component contains a cycle; following the unique outgoing
// edge from any node must eventually repeat, hence every node of the
// component flows into one cycle.  A node has only one outgoing edge and so
// cannot feed two different cycles; therefore every component is exactly one
// cycle with in-trees hanging on it (a unicyclic pseudoforest).
//
// Tree part.  Peel leaves of the in-trees by indegree (Kahn).  For a node u
// let dp0[u] / dp1[u] be the best total weight of the peeled part of u's
// in-tree when u is excluded / included.  Initially dp0[u] = 0 and
// dp1[u] = w[u].  When a peeled node u is attached to p = h[u]:
//     dp0[p] += max(dp0[u], dp1[u])      (p excluded: u is free)
//     dp1[p] += dp0[u]                   (p included: u must be excluded)
// A node is peeled only after all of its in-tree children have been peeled,
// so its two values are final when they are added to its parent.  After
// peeling, the nodes with positive remaining indegree are exactly the cycle
// nodes, and their dp values already contain all hanging trees.
//
// Cycle part.  Let the cycle be c[0], c[1] = h[c[0]], ..., c[k-1], with
// h[c[k-1]] = c[0]; its edges are (c[i], c[i+1]) and (c[k-1], c[0]).
// Two cases:
//   (A) c[0] excluded.  Ordinary path DP on c[1..k-1]: E / I is the best
//       value of the processed prefix with its last node excluded / included.
//       Transition nE = dp0[c[i]] + max(E, I), nI = dp1[c[i]] + E.
//   (B) c[0] included.  Then c[1] and c[k-1] are both forced excluded.  Start
//       from I = dp1[c[0]], force c[1] excluded, run the same path DP, and at
//       the end require c[k-1] excluded, so only state E is valid.
// The component answer is the better case; components are independent, so
// their answers are summed.
//
// Correctness.  The recurrences enumerate exactly the independent sets of a
// rooted in-tree (standard include/exclude DP).  The two cycle cases cover
// every independent set of the cycle, because any independent set either
// excludes c[0] or includes it, and if it includes c[0] it cannot contain
// c[1] or c[k-1].  Thus the maximum over the two cases is the exact maximum
// of the component, and summing over components is exact because there are no
// edges between components.
//
// Complexity: O(n) time (every node is peeled once and every cycle node is
// visited once) and O(n) memory.  With n <= 10^6 and w[i] <= 10^6 the answer
// is at most 10^12, which fits in a signed 64-bit integer (no overflow in any
// partial sum: every partial sum is bounded by the total weight).
//
// Input: standard input.  Output: standard output (checker "lines").
#include <cstdio>
#include <algorithm>

static const int MAXN = 1000000 + 5;

static int n;
static int w[MAXN];
static int hate[MAXN];
static int indeg[MAXN];
static long long dp0[MAXN];
static long long dp1[MAXN];
static int que[MAXN];
static int cyc[MAXN];
static unsigned char seen[MAXN];

static const long long NEG = -(1LL << 60);

// Fast input: integers only (no sign needed, but the reader accepts '-').
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt(void) {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return 0;
        c = gc();
    }
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x * sign;
}

int main(void) {
    n = readInt();
    if (n <= 0) return 0;

    for (int i = 1; i <= n; ++i) {
        w[i] = readInt();
        hate[i] = readInt();
        ++indeg[hate[i]];
        dp0[i] = 0;
        dp1[i] = w[i];
        seen[i] = 0;
    }

    // Peel the in-trees.  A node enters the queue only when its remaining
    // indegree is zero, i.e. all of its in-tree children are already final.
    int head = 0, tail = 0;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0) que[tail++] = i;

    while (head < tail) {
        int u = que[head++];
        int p = hate[u];
        dp0[p] += (dp0[u] > dp1[u] ? dp0[u] : dp1[u]);
        dp1[p] += dp0[u];
        if (--indeg[p] == 0) que[tail++] = p;
    }

    long long answer = 0;

    for (int i = 1; i <= n; ++i) {
        if (indeg[i] <= 0 || seen[i]) continue;

        // Collect this cycle in the direction of the hate pointers.
        int k = 0;
        int u = i;
        do {
            seen[u] = 1;
            cyc[k++] = u;
            u = hate[u];
        } while (u != i);

        // Case (A): c[0] is excluded.
        long long best0;
        {
            long long E = dp0[cyc[0]];
            long long I = NEG;
            for (int j = 1; j < k; ++j) {
                long long nI = dp1[cyc[j]] + E;
                long long t = (E > I ? E : I);
                long long nE = dp0[cyc[j]] + t;
                E = nE;
                I = nI;
            }
            best0 = (E > I ? E : I);
        }

        // Case (B): c[0] is included, so c[1] and c[k-1] are excluded.
        long long best1;
        {
            long long E = NEG;
            long long I = dp1[cyc[0]];
            if (k >= 2) {
                E = dp0[cyc[1]] + I;
                I = NEG;
            }
            for (int j = 2; j < k; ++j) {
                long long nI = dp1[cyc[j]] + E;
                long long t = (E > I ? E : I);
                long long nE = dp0[cyc[j]] + t;
                E = nE;
                I = nI;
            }
            best1 = E;
        }

        // A one-node cycle is impossible under the statement (h[i] != i).
        // Should it ever appear, case (A) is the only feasible one because
        // the single node conflicts with itself, which is exactly what the
        // two cases above produce (best1 is NEG for k == 1).
        long long best = (best0 > best1 ? best0 : best1);
        answer += best;
    }

    printf("%lld\n", answer);
    return 0;
}
