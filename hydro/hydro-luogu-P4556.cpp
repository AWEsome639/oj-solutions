/*
 * Hydro pid 8583 / luogu P4556
 * "Segment Tree Merge (template)" : n-node tree, m path updates.
 * Each update (x,y,z) adds one bag of type z to EVERY node on path x..y.
 * After all updates print, for each node, the type with the largest count;
 * ties -> smallest type id; a node with no bags prints 0.
 *
 * Derivation.
 *  1) A path add on a tree is a "tree difference": add +1 of type z at x,
 *     +1 at y, -1 at lca(x,y), -1 at parent(lca(x,y)).  The value of a node
 *     then equals the sum of its whole subtree, because every node below the
 *     LCA is balanced out, the LCA keeps +1, and the parent of the LCA is the
 *     first node that must not be updated (its subtree sum gets -1+1 = 0).
 *  2) "Sum over the subtree" is done by merging the per-node structures
 *     bottom-up: merge(child) into parent.  A dynamic segment tree keyed by
 *     the type id, whose nodes store the max count, supports:
 *        point add  O(log V)
 *        merge(a,b) O(nodes actually touched)  -> total O((n+m) log V)
 *  3) Because merge destroys the donor, the answer of v must be taken
 *     BEFORE v is merged into its parent.  A reverse BFS order does exactly
 *     that (all children come later in BFS order, so they are merged into v
 *     before v is visited).
 *  4) Tie-break = smallest type.  Instead of storing an argmax field we walk
 *     down from the root preferring the left (small) child whenever its max
 *     is >= the right one: that yields the leftmost maximum.  Type ids are
 *     coordinate compressed; the map stays order preserving, so "leftmost
 *     compressed id" is "smallest original type".
 *  5) Memory: each of the 4 difference points allocates <= 1+ceil(log2 V)
 *     nodes, so the cap is 4*(m+2)*(log2 V+2).  Merging pops the absorbed
 *     node onto a free list and NewNode() reuses it (no leak, no growth).
 *
 * Complexity: O((n+m) log n) time, O((n+m) log V) memory.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

static const int MAXN = 100005;
static const int LOGN = 18;

static int n, m;
static int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt;
static int par[MAXN], depth[MAXN], ord[MAXN], ordLen;
static int up[LOGN][MAXN];

/* dynamic segment tree over compressed type ids [1..K] */
static int *sL, *sR, *sMx;   /* left child, right child, max count in range */
static int nodeCnt, freeTop;
static int *freeList;

static int K;                /* number of distinct types */
static int *zVal;            /* compressed id -> original type */
static int rootv[MAXN];      /* segment tree root of each tree node */

static int NewNode() {
    int x;
    if (freeTop) x = freeList[--freeTop];
    else x = ++nodeCnt;
    sL[x] = sR[x] = 0;
    sMx[x] = 0;
    return x;
}

static void Recycle(int x) { freeList[freeTop++] = x; }

static void PushUp(int x) {
    int a = sL[x], b = sR[x];
    int va = a ? sMx[a] : 0;
    int vb = b ? sMx[b] : 0;
    sMx[x] = va > vb ? va : vb;
}

static void Insert(int &node, int l, int r, int pos, int delta) {
    if (!node) node = NewNode();
    if (l == r) { sMx[node] += delta; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) Insert(sL[node], l, mid, pos, delta);
    else            Insert(sR[node], mid + 1, r, pos, delta);
    PushUp(node);
}

static int MergeTree(int a, int b, int l, int r) {
    if (!a || !b) return a ? a : b;
    if (l == r) {                       /* both are the same key: add counts */
        sMx[a] += sMx[b];
        Recycle(b);                     /* donor node is dead -> recycle */
        return a;
    }
    int mid = (l + r) >> 1;
    sL[a] = MergeTree(sL[a], sL[b], l, mid);
    sR[a] = MergeTree(sR[a], sR[b], mid + 1, r);
    Recycle(b);
    PushUp(a);
    return a;
}

/* leftmost key holding the maximum, or 0 when the maximum is 0 */
static int ArgMaxLeft(int node, int l, int r) {
    while (l < r) {
        int mid = (l + r) >> 1;
        int a = sL[node], b = sR[node];
        int va = a ? sMx[a] : 0;
        int vb = b ? sMx[b] : 0;
        if (va >= vb) { node = a; r = mid; }   /* tie -> go left (smaller) */
        else          { node = b; l = mid + 1; }
    }
    return l;
}

static int Lca(int u, int v) {
    if (depth[u] < depth[v]) { int t = u; u = v; v = t; }
    int d = depth[u] - depth[v], k = 0;
    while (d) {
        if (d & 1) u = up[k][u];
        d >>= 1; ++k;
    }
    if (u == v) return u;
    for (int j = LOGN - 1; j >= 0; --j)
        if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }
    return up[0][u];
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    ecnt = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 1; i < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        ++ecnt; to[ecnt] = b; nxt[ecnt] = head[a]; head[a] = ecnt;
        ++ecnt; to[ecnt] = a; nxt[ecnt] = head[b]; head[b] = ecnt;
    }

    /* ---- iterative BFS: parent, depth, and a parent-before-child order ---- */
    ordLen = 0;
    par[1] = 0; depth[1] = 0;
    ord[ordLen++] = 1;
    for (int i = 0; i < ordLen; ++i) {
        int u = ord[i];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            depth[v] = depth[u] + 1;
            ord[ordLen++] = v;
        }
    }

    for (int v = 0; v <= n; ++v) up[0][v] = par[v];
    for (int j = 1; j < LOGN; ++j)
        for (int v = 0; v <= n; ++v) up[j][v] = up[j - 1][up[j - 1][v]];

    /* ---- read the m updates ---- */
    int *qx = new int[m + 1], *qy = new int[m + 1], *qz = new int[m + 1];
    int *zs = new int[m + 1];
    for (int i = 1; i <= m; ++i) {
        scanf("%d %d %d", &qx[i], &qy[i], &qz[i]);
        zs[i] = qz[i];
    }
    std::sort(zs + 1, zs + m + 1);
    K = 0;
    for (int i = 1; i <= m; ++i)
        if (i == 1 || zs[i] != zs[i - 1]) zs[++K] = zs[i];
    zVal = zs;

    /* node cap: 4 difference points, each <= height+2 fresh nodes (+slack) */
    int height = 1;
    while ((1 << height) < K) ++height;
    long long capLL = 4LL * (m + 2) * (height + 4) + 16;
    int cap = (int)capLL;
    sL = (int *)malloc(sizeof(int) * cap);
    sR = (int *)malloc(sizeof(int) * cap);
    sMx = (int *)malloc(sizeof(int) * cap);
    freeList = (int *)malloc(sizeof(int) * cap);
    if (!sL || !sR || !sMx || !freeList) return 1;
    nodeCnt = 0; freeTop = 0;

    for (int i = 1; i <= n; ++i) rootv[i] = 0;

    for (int i = 1; i <= m; ++i) {
        int x = qx[i], y = qy[i];
        int pos = (int)(std::lower_bound(zs + 1, zs + K + 1, qz[i]) - zs);
        int l = Lca(x, y);
        Insert(rootv[x], 1, K, pos, 1);
        Insert(rootv[y], 1, K, pos, 1);
        Insert(rootv[l], 1, K, pos, -1);
        if (par[l]) Insert(rootv[par[l]], 1, K, pos, -1);
    }

    /* reverse BFS order: children already merged into v when we get to v */
    static int ans[MAXN];
    for (int i = ordLen - 1; i >= 0; --i) {
        int v = ord[i];
        int r = rootv[v];
        if (r && sMx[r] > 0) ans[v] = zVal[ArgMaxLeft(r, 1, K)];
        else ans[v] = 0;
        if (par[v]) rootv[par[v]] = MergeTree(rootv[par[v]], r, 1, K);
    }

    for (int i = 1; i <= n; ++i) printf("%d\n", ans[i]);
    return 0;
}
