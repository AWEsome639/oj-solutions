// LibreOJ #10162 "Yi Ben Tong 5.2 Exercise 5" Knights  (ZJOI 2008)
// n <= 1e6, value[i] <= 1e6, every knight hates exactly one other knight.
//
// ---------------------------------------------------------------------------
// MODEL AND DERIVATION
// ---------------------------------------------------------------------------
// Build a directed edge i -> hate[i].  Every vertex has out-degree exactly 1,
// so every weakly connected component contains exactly one directed cycle
// (a functional graph); the component is a "base cycle tree": one cycle with
// rooted trees hanging on it.  The constraint "i and hate[i] cannot both be
// chosen" is an undirected edge, so on each component we need a maximum
// weight independent set.  Different components are independent, so the
// answer is the sum of their optima.
//
// (1) Tree part.  For a node u outside the cycle let dp0[u] / dp1[u] be the
//     best value of the subtree of u when u is excluded / included:
//         dp0[u] = sum over children c of max(dp0[c], dp1[c])
//         dp1[u] = value[u] + sum over children c of dp0[c]
//     All trees are rooted at cycle nodes.
//
// (2) Finding the cycle without recursion (n = 1e6 would overflow the stack).
//     indeg[v] = number of knights that hate v.  Repeatedly remove a vertex
//     with indeg 0 (a leaf of the remaining forest) and merge its DP into its
//     out-neighbour.  A vertex is removed iff it is not on a cycle, because
//     every cycle vertex always keeps at least one in-edge from the cycle.
//     What remains is exactly the disjoint union of the directed cycles.
//     The process is a Kahn topological peel; it is iterative and O(n).
//
// (3) Cycle part.  Let the cycle be c[0], c[1], ..., c[k-1] with
//     hate[c[i]] = c[(i+1) mod k].  dp0/dp1 of a cycle node already contain
//     all of its hanging tree.  Only the cycle edges remain; break the cycle
//     by considering two cases:
//       A. c[0] is excluded: the rest is a path c[1]..c[k-1], ordinary path DP.
//       B. c[0] is included: then c[1] and c[k-1] are excluded and the middle
//          c[2]..c[k-2] is a path (empty when k = 3).
//     The answer of the component is max(A, B).  k = 2 is handled directly:
//     the two nodes hate each other and at most one of them can be taken.
//
// Complexity: O(n) time, O(n) memory (about 37 MB for n = 1e6).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 1000005;

static int n;
static int val[MAXN];
static int hate[MAXN];
static int indeg[MAXN];
static long long dp0[MAXN], dp1[MAXN];
static int que[MAXN];
static unsigned char vis[MAXN];
static int cyc[MAXN];

// Fast input: all numbers are positive, so no sign handling is needed.
static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c < '0' || c > '9') c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    n = readInt();
    for (int i = 1; i <= n; ++i) {
        val[i] = readInt();
        hate[i] = readInt();
        ++indeg[hate[i]];
        dp0[i] = 0;
        dp1[i] = val[i];
    }

    // (2) Peel all non-cycle vertices, merging DP values into parents.
    int head = 0, tail = 0;
    for (int i = 1; i <= n; ++i)
        if (indeg[i] == 0) que[tail++] = i;

    while (head < tail) {
        int u = que[head++];
        int p = hate[u];
        dp0[p] += max(dp0[u], dp1[u]);
        dp1[p] += dp0[u];
        if (--indeg[p] == 0) que[tail++] = p;
    }

    // (3) Every vertex with indeg > 0 is on a cycle; process each cycle once.
    long long answer = 0;
    memset(vis, 0, sizeof(vis));
    for (int s = 1; s <= n; ++s) {
        if (indeg[s] == 0 || vis[s]) continue;

        int k = 0, cur = s;
        while (!vis[cur]) {
            vis[cur] = 1;
            cyc[k++] = cur;
            cur = hate[cur];
        }

        long long best;
        if (k == 1) {
            // Unreachable under the statement (nobody hates himself); kept as
            // a guard so malformed input can never index out of bounds.
            best = dp0[cyc[0]];
        } else if (k == 2) {
            int a = cyc[0], b = cyc[1];
            // A: a excluded, b free.   B: a included, b excluded.
            long long A = dp0[a] + max(dp0[b], dp1[b]);
            long long B = dp1[a] + dp0[b];
            best = max(A, B);
        } else {
            // Case A: c[0] excluded, path c[1] .. c[k-1].
            long long f0 = dp0[cyc[1]], f1 = dp1[cyc[1]];
            for (int i = 2; i < k; ++i) {
                int u = cyc[i];
                long long g0 = max(f0, f1) + dp0[u];
                long long g1 = f0 + dp1[u];
                f0 = g0;
                f1 = g1;
            }
            long long A = dp0[cyc[0]] + max(f0, f1);

            // Case B: c[0] included, c[1] and c[k-1] excluded,
            // path c[2] .. c[k-2] (empty for k = 3).
            long long B = dp1[cyc[0]] + dp0[cyc[1]] + dp0[cyc[k - 1]];
            if (k >= 4) {
                long long g0 = dp0[cyc[2]], g1 = dp1[cyc[2]];
                for (int i = 3; i <= k - 2; ++i) {
                    int u = cyc[i];
                    long long h0 = max(g0, g1) + dp0[u];
                    long long h1 = g0 + dp1[u];
                    g0 = h0;
                    g1 = h1;
                }
                B += max(g0, g1);
            }
            best = max(A, B);
        }
        answer += best;
    }

    printf("%lld\n", answer);
    return 0;
}
