// LOJ 6005 - "Network Flow 24" Longest Non-Decreasing Subsequence
// https://loj.ac/p/6005
// Constraints: n <= 500, 1 s, 256 MiB, strict line checker, stdin/stdout.
//
// ---------------------------------------------------------------------------
// Derivation (why the model is exact)
// ---------------------------------------------------------------------------
// Let a[1..n] be the sequence. "Increasing" in the statement means
// NON-DECREASING: i1 < i2 < ... < ik and a[i1] <= a[i2] <= ... <= a[ik].
//
// f[i] = length of the longest non-decreasing subsequence ending at i
//      = 1 + max{ f[j] : j < i, a[j] <= a[i] }, or 1 if no such j.
// s = max f[i] is the answer to question 1.
//
// KEY LEMMA. For every non-decreasing subsequence i1 < ... < ik we have
// f[i_{t+1}] >= f[i_t] + 1 (append i_{t+1} to the best subsequence ending at
// i_t), hence f[i_t] >= t. If k = s, then 1 <= f[i1] < ... < f[is] <= s is a
// strictly increasing sequence of s integers, so necessarily f[i_t] = t.
// Therefore every length-s subsequence visits layers f = 1,2,...,s in order,
// and conversely every path that follows layers 1,2,...,s is a length-s
// non-decreasing subsequence. Two subsequences are index-disjoint iff their
// paths share no split vertex (the split node has capacity 1).
//
// QUESTION 2: split each vertex i into in(i) -> out(i) with capacity 1.
//   S -> in(i) capacity 1 if f[i] == 1;
//   out(i) -> T capacity 1 if f[i] == s;
//   out(j) -> in(i) capacity 1 for j < i, f[i] == f[j] + 1, a[j] <= a[i].
// Max flow = maximum number of vertex-disjoint S-T paths = answer 2.
//
// QUESTION 3: x1 and xn may be reused by several subsequences, so the split
// capacity of vertex 1 and vertex n becomes INF, as do S -> in(1) and
// out(n) -> T. All other capacities stay 1, including every transition edge:
// a path (an index subsequence) therefore cannot be repeated, which is exactly
// the "distinct subsequences" requirement of the statement. Rebuilding the
// network from scratch (instead of patching residual capacities) is simpler
// and safe.
// Max flow of that network = answer 3.
//
// EDGE CASE s == 1: every single element is already a length-1 subsequence,
// and question 3 asks for DISTINCT subsequences: reusing x1/xn cannot create a
// new one, so both answers are n. The flow network must not be built here
// because the INF capacities of vertices 1 and n would make it unbounded.
//
// Complexity: O(n^2) DP + Dinic on O(n^2) edges / O(n) vertices. With n = 500
// the flow phase is tiny (flow value <= n = 500), far below the limits.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 505;
static const int MAXV = 2 * MAXN + 5;
static const int MAXE = 600000;   // 2 * (n(n-1)/2 + 3n) <= 253k, with margin
static const int INF  = 1000000000;

int n, s;
long long a[MAXN];   // statement gives no bound on x_i; 64-bit is safe
int f[MAXN];

int head[MAXV], nxt[MAXE], to[MAXE], cap[MAXE], ecnt;
int level[MAXV], it[MAXV], que[MAXV];

static void initGraph(void) {
    memset(head, -1, sizeof(head));
    ecnt = 0;
}

static void addEdge(int u, int v, int c) {
    to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

static bool bfs(int S, int T) {
    for (int i = 0; i <= T; i++) level[i] = -1;
    int qh = 0, qt = 0;
    que[qt++] = S;
    level[S] = 0;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] > 0 && level[v] < 0) {
                level[v] = level[u] + 1;
                que[qt++] = v;
            }
        }
    }
    return level[T] >= 0;
}

static int dfs(int u, int T, int pushed) {
    if (u == T || pushed == 0) return pushed;
    for (int &e = it[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (cap[e] > 0 && level[v] == level[u] + 1) {
            int tr = dfs(v, T, min(pushed, cap[e]));
            if (tr > 0) {
                cap[e] -= tr;
                cap[e ^ 1] += tr;
                return tr;
            }
        }
    }
    return 0;
}

static int maxflow(int S, int T) {
    int flow = 0;
    while (bfs(S, T)) {
        for (int i = 0; i <= T; i++) it[i] = head[i];
        int pushed;
        while ((pushed = dfs(S, T, INF)) > 0) flow += pushed;
    }
    return flow;
}

// Build the layered network and return its max flow.
// allowRepeat == false: every element may be used once (question 2).
// allowRepeat == true : x1 and xn may be reused (question 3).
static int solve(bool allowRepeat) {
    const int S = 2 * n + 1;
    const int T = 2 * n + 2;
    initGraph();

    for (int i = 1; i <= n; i++) {
        int splitCap = (allowRepeat && (i == 1 || i == n)) ? INF : 1;
        addEdge(i, n + i, splitCap);

        if (f[i] == 1) {
            int srcCap = (allowRepeat && i == 1) ? INF : 1;
            addEdge(S, i, srcCap);
        }
        if (f[i] == s) {
            int snkCap = (allowRepeat && i == n) ? INF : 1;
            addEdge(n + i, T, snkCap);
        }
        for (int j = 1; j < i; j++) {
            if (f[j] + 1 == f[i] && a[j] <= a[i]) {
                addEdge(n + j, i, 1);
            }
        }
    }
    return maxflow(S, T);
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    s = 0;
    for (int i = 1; i <= n; i++) {
        f[i] = 1;
        for (int j = 1; j < i; j++) {
            if (a[j] <= a[i] && f[j] + 1 > f[i]) f[i] = f[j] + 1;
        }
        if (f[i] > s) s = f[i];
    }

    printf("%d\n", s);
    if (s == 1) {
        printf("%d\n%d\n", n, n);
        return 0;
    }
    printf("%d\n", solve(false));
    printf("%d\n", solve(true));
    return 0;
}
