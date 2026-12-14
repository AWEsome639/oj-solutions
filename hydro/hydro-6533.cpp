// =====================================================================
// Hydro pid 6533 | luogu#P2495 [SDOI2011] "Consumption War"
// (the standard virtual-tree problem, 44 tried / 14 accepted)
//
// MODEL
//   A weighted tree rooted at island 1.  Each query marks k islands that
//   carry energy (the statement guarantees h_i != 1).  We delete edges so
//   that no marked island is connected to the root, minimising the sum of
//   deleted edge weights.
//
// KEY OBSERVATION
//   On a rooted tree any root->v path is a chain, so one deleted edge on it
//   separates v (and everything below) from the root.  Let
//       mn[v] = min edge weight on the path 1 -> v.
//   Cutting the mn[v] edge is the cheapest way to remove v's whole subtree.
//
// DP ON THE VIRTUAL TREE
//   f[v] = cost to neutralise exactly the marked nodes inside v's compressed
//   subtree, assuming nothing above v is touched.
//       v is marked : f[v] = mn[v]
//                     (v itself must be cut off; the cheapest such cut is on
//                      its own root path, and it also covers descendants)
//       otherwise   : f[v] = min(mn[v], sum of f[child])
//                     (either buy the whole subtree at mn[v], or let every
//                      child pay for itself)
//   Answer = f[1]; the root is never marked, and mn[1] = +inf.
//   The min is taken at every node, so a shared "cut above" chosen by two
//   children is automatically replaced by the cheaper mn[parent]; that is
//   why using the global root minimum (instead of the minimum on the
//   virtual edge only) is safe and never double counts in the final value.
//
// VIRTUAL TREE
//   Only the marked nodes, their pairwise LCAs and the root matter.  Sort
//   by DFS entry time, add LCA of every adjacent pair, sort, then link with
//   a stack: the parent of v is the deepest previously inserted ancestor.
//   All work per query is O(k log k + k log n).
//
// COMPLEXITY
//   Preprocess O(n log n) (iterative DFS + binary lifting, no recursion so a
//   250000-long chain is safe).  Each query O(k log k + k log n).
//   Total O((n + sum k) log n) time, O(n log n) memory.
// =====================================================================
#include <cstdio>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 250005;
static const int LOG  = 20;                  /* 2^18 > 250000, 20 is safe */
static const long long INF = (long long)4e18;

static int n;
static int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], wt[MAXN << 1], ecnt;
static int tin[MAXN], tout[MAXN], timer_;
static int up[LOG][MAXN];                    /* up[j][v] = 2^j-th ancestor */
static long long mnv[MAXN];                  /* cheapest edge on 1 -> v */

static void addEdge(int u, int v, int w) {
    to[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; wt[ecnt] = w; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

/* Iterative DFS: recursion depth would be n on a chain. */
static void build(void) {
    static int it[MAXN], st[MAXN];
    int top = 0;
    up[0][1] = 0;
    mnv[1] = INF;
    it[1] = head[1];
    tin[1] = ++timer_;
    st[0] = 1;
    while (top >= 0) {
        int v = st[top];
        int e = it[v];
        if (e != -1) {
            it[v] = nxt[e];
            int u = to[e];
            if (u == up[0][v]) continue;
            up[0][u] = v;
            for (int j = 1; j < LOG; ++j) up[j][u] = up[j - 1][up[j - 1][u]];
            mnv[u] = (mnv[v] < (long long)wt[e]) ? mnv[v] : (long long)wt[e];
            tin[u] = ++timer_;
            it[u] = head[u];
            st[++top] = u;
        } else {
            tout[v] = ++timer_;
            --top;
        }
    }
}

static inline bool isAnc(int a, int b) {
    return tin[a] <= tin[b] && tout[b] <= tout[a];
}

static int lca(int a, int b) {
    if (isAnc(a, b)) return a;
    if (isAnc(b, a)) return b;
    for (int j = LOG - 1; j >= 0; --j) {
        int p = up[j][a];
        if (p && !isAnc(p, b)) a = p;
    }
    return up[0][a];
}

static int keyv[MAXN], nodes[MAXN << 1], vpar[MAXN], isKey[MAXN];
static long long dp[MAXN];
static char obuf[1 << 23];
static int olen;

static bool cmpTin(int a, int b) { return tin[a] < tin[b]; }

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        if (scanf("%d%d%d", &u, &v, &w) != 3) return 0;
        addEdge(u, v, w);
    }
    build();

    int m;
    if (scanf("%d", &m) != 1) return 0;
    while (m--) {
        int k;
        if (scanf("%d", &k) != 1) break;
        int kk = 0;
        for (int i = 0; i < k; ++i) {
            int x;
            if (scanf("%d", &x) != 1) break;
            if (x != 1) keyv[kk++] = x;      /* guaranteed by the statement */
        }
        if (kk == 0) {                        /* defensive: root marked */
            olen += snprintf(obuf + olen, sizeof(obuf) - olen, "0\n");
            continue;
        }
        sort(keyv, keyv + kk, cmpTin);
        int uq = 1;                           /* drop duplicate marks */
        for (int i = 1; i < kk; ++i)
            if (keyv[i] != keyv[uq - 1]) keyv[uq++] = keyv[i];

        int cnt = 0;
        nodes[cnt++] = 1;                     /* virtual tree is rooted at 1 */
        for (int i = 0; i < uq; ++i) {
            nodes[cnt++] = keyv[i];
            isKey[keyv[i]] = 1;
        }
        for (int i = 1; i < uq; ++i) nodes[cnt++] = lca(keyv[i - 1], keyv[i]);

        sort(nodes, nodes + cnt, cmpTin);
        int un = 1;
        for (int i = 1; i < cnt; ++i)
            if (nodes[i] != nodes[un - 1]) nodes[un++] = nodes[i];
        cnt = un;

        static int stk[MAXN << 1];
        int top = 0;
        stk[0] = nodes[0];                    /* nodes[0] == 1: smallest tin */
        for (int i = 1; i < cnt; ++i) {
            while (!isAnc(stk[top], nodes[i])) --top;
            vpar[nodes[i]] = stk[top];
            stk[++top] = nodes[i];
        }

        for (int i = 0; i < cnt; ++i) dp[nodes[i]] = 0;
        for (int i = cnt - 1; i >= 1; --i) {
            int v = nodes[i];
            long long val = dp[v];
            if (isKey[v]) val = mnv[v];
            else if (mnv[v] < val) val = mnv[v];
            dp[v] = val;
            dp[vpar[v]] += val;
        }
        olen += snprintf(obuf + olen, sizeof(obuf) - olen, "%lld\n", dp[1]);

        for (int i = 0; i < uq; ++i) isKey[keyv[i]] = 0;
        if (olen > (1 << 22)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
