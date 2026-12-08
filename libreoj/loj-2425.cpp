// LOJ #2425 "NOIP2015" Transportation Plan
//
// Problem: tree on n vertices with non-negative edge weights t_i.
// There are m paths (u_j, v_j); all start simultaneously.  We may turn
// EXACTLY ONE edge into a wormhole (its crossing time becomes 0).  Minimize
// the maximum path length after that single change.
//
// Algorithm: binary search the answer x, plus edge difference on the tree.
//
// Feasibility of x:
//   Let S = { j : len_j > x }, c = |S|, mx = max len_j.
//   - If c == 0 then x is feasible (answer already <= x).
//   - Otherwise the removed edge e must lie on EVERY path of S: a path of S
//     that avoids e keeps its length > x, so x would be infeasible.
//   - If e lies on every path of S, the new maximum is mx - w(e) (paths
//     outside S are already <= x and removing e can only shorten them).
//     Hence x is feasible iff some e is contained in all paths of S and
//     w(e) >= mx - x.
//
// Counting, for every edge, how many paths of S contain it:
//   Root the tree.  For each path (u,v) with l = lca(u,v) do
//       diff[u] += 1, diff[v] += 1, diff[l] -= 2.
//   After summing diff over subtrees (children before parent), for a
//   non-root vertex v the value sum(v) equals the number of marked paths
//   that use the edge (parent[v], v).  This is EDGE difference, not point
//   difference.  So the edge (parent[v], v) is on all c paths iff
//   sum(v) == c.
//
// Monotonicity: if x is feasible then x+1 is feasible with the same edge
// (S only shrinks and mx - w(e) <= x < x+1), so binary search is valid.
// Lower bound 0, upper bound max path length (remove nothing).
//
// Complexity: O(n log n + m log n + (n + m) log(maxLen)).
//   LCA is precomputed once; every feasibility test is O(n + m).
//
// All arithmetic fits in 32-bit signed int: max path length is
// (n-1) * 1000 <= 299999000 < 2^31.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 300000 + 5;
static const int LOG = 20;  // 2^19 = 524288 > 300000

int n, m;
int head[MAXN], eto[2 * MAXN], enxt[2 * MAXN], ew[2 * MAXN], ecnt = 0;
int par_[MAXN], dep_[MAXN], dist_[MAXN], wpar_[MAXN];
int ord_[MAXN], ocnt = 0;
int stk_[MAXN];
int pu_[MAXN], pv_[MAXN], plca_[MAXN], plen_[MAXN];
int dif_[MAXN];
int *up_ = 0;  // up_[v * LOG + k] = 2^k-th ancestor of v

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static inline void addEdge(int u, int v, int w) {
    eto[++ecnt] = v;
    ew[ecnt] = w;
    enxt[ecnt] = head[u];
    head[u] = ecnt;
}

static void buildTree() {
    // Iterative DFS from root 1; ord_ is a preorder, so reversing it gives
    // an order in which every child is processed before its parent.
    par_[1] = 0;
    dep_[1] = 0;
    dist_[1] = 0;
    wpar_[1] = 0;
    int top = 0;
    stk_[top++] = 1;
    ocnt = 0;
    while (top > 0) {
        int v = stk_[--top];
        ord_[ocnt++] = v;
        for (int e = head[v]; e; e = enxt[e]) {
            int u = eto[e];
            if (u == par_[v]) continue;
            par_[u] = v;
            dep_[u] = dep_[v] + 1;
            dist_[u] = dist_[v] + ew[e];
            wpar_[u] = ew[e];
            stk_[top++] = u;
        }
    }
    up_ = new int[(size_t)(n + 1) * LOG];
    for (int v = 0; v <= n; ++v)
        for (int k = 0; k < LOG; ++k) up_[(size_t)v * LOG + k] = 0;
    for (int v = 1; v <= n; ++v) up_[(size_t)v * LOG] = par_[v];
    for (int k = 1; k < LOG; ++k)
        for (int v = 1; v <= n; ++v)
            up_[(size_t)v * LOG + k] =
                up_[(size_t)up_[(size_t)v * LOG + (k - 1)] * LOG + (k - 1)];
}

static inline int lca(int u, int v) {
    if (dep_[u] < dep_[v]) swap(u, v);
    int d = dep_[u] - dep_[v];
    for (int k = 0; k < LOG; ++k)
        if ((d >> k) & 1) u = up_[(size_t)u * LOG + k];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k) {
        int a = up_[(size_t)u * LOG + k];
        int b = up_[(size_t)v * LOG + k];
        if (a != b) {
            u = a;
            v = b;
        }
    }
    return up_[(size_t)u * LOG];
}

static bool feasible(int x) {
    int c = 0, mx = 0;
    for (int j = 0; j < m; ++j) {
        if (plen_[j] > x) {
            ++c;
            if (plen_[j] > mx) mx = plen_[j];
        }
    }
    if (c == 0) return true;
    memset(dif_, 0, (size_t)(n + 2) * sizeof(int));
    for (int j = 0; j < m; ++j) {
        if (plen_[j] > x) {
            ++dif_[pu_[j]];
            ++dif_[pv_[j]];
            dif_[plca_[j]] -= 2;
        }
    }
    // Children before parents; skip index 0 (the root has no parent edge).
    for (int i = ocnt - 1; i > 0; --i) {
        int v = ord_[i];
        int p = par_[v];
        dif_[p] += dif_[v];
        if (dif_[v] == c && wpar_[v] >= mx - x) return true;
    }
    return false;
}

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i < n; ++i) {
        int a = readInt(), b = readInt(), t = readInt();
        addEdge(a, b, t);
        addEdge(b, a, t);
    }
    buildTree();
    int maxLen = 0;
    for (int j = 0; j < m; ++j) {
        int u = readInt(), v = readInt();
        int l = lca(u, v);
        pu_[j] = u;
        pv_[j] = v;
        plca_[j] = l;
        plen_[j] = dist_[u] + dist_[v] - 2 * dist_[l];
        if (plen_[j] > maxLen) maxLen = plen_[j];
    }
    int lo = 0, hi = maxLen;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
