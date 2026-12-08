#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
static const int MAXN = 100005;
static vector<int> adj[MAXN];
static int dfn[MAXN], sz[MAXN], dep[MAXN], par[MAXN];
static int up_[18][MAXN];
static int n, m;
// ---------- iterative DFS for dfn/sz/dep/par ----------
static int stk[MAXN], it[MAXN], top;
static void buildTree() {
    top = 0; int timer = 0;
    stk[top++] = 1; par[1] = 0; dep[1] = 0; it[1] = 0;
    dfn[1] = ++timer; sz[1] = 1;
    while (top) {
        int u = stk[top - 1];
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1;
            dfn[v] = ++timer; sz[v] = 1;
            stk[top++] = v;
        } else {
            top--;
            if (top) sz[stk[top - 1]] += sz[u];
        }
    }
}
// ---------- segment tree: range add, range max, point query ----------
static int mx[MAXN * 4], lz[MAXN * 4];
static void build(int p, int l, int r, const vector<int> &val) {
    lz[p] = 0;
    if (l == r) { mx[p] = val[l]; return; }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, val); build(p << 1 | 1, mid + 1, r, val);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
}
static void addq(int p, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { mx[p] += v; lz[p] += v; return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) addq(p << 1, l, mid, ql, qr, v);
    if (qr > mid) addq(p << 1 | 1, mid + 1, r, ql, qr, v);
    mx[p] = max(mx[p << 1], mx[p << 1 | 1]) + lz[p];
}
static int qmax(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mx[p];
    int mid = (l + r) >> 1, res = -1000000000;
    if (ql <= mid) res = max(res, qmax(p << 1, l, mid, ql, qr));
    if (qr > mid) res = max(res, qmax(p << 1 | 1, mid + 1, r, ql, qr));
    return res + lz[p];
}
// ---------- LCT (access only) ----------
static int fa[MAXN], ch[MAXN][2];
static inline bool isroot(int x) { int f = fa[x]; return f == 0 || (ch[f][0] != x && ch[f][1] != x); }
static void rotate(int x) {
    int y = fa[x], z = fa[y], k = (ch[y][1] == x), w = ch[x][!k];
    if (!isroot(y)) ch[z][ch[z][1] == y] = x;
    ch[x][!k] = y; ch[y][k] = w;
    if (w) fa[w] = y;
    fa[y] = x; fa[x] = z;
}
static void splay(int x) {
    while (!isroot(x)) {
        int y = fa[x], z = fa[y];
        if (!isroot(y)) {
            if ((ch[y][0] == x) == (ch[z][0] == y)) rotate(y); else rotate(x);
        }
        rotate(x);
    }
}
static inline int leftmost(int x) { while (ch[x][0]) x = ch[x][0]; return x; }
static inline void subtreeAdd(int u, int d) { addq(1, 1, n, dfn[u], dfn[u] + sz[u] - 1, d); }
static void access(int x) {
    int y = 0;
    while (x) {
        splay(x);
        if (ch[x][1]) { int t = leftmost(ch[x][1]); subtreeAdd(t, 1); }
        if (y) subtreeAdd(leftmost(y), -1);
        ch[x][1] = y;
        y = x; x = fa[x];
    }
}
static int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int k = 0; k < 18; k++) if (d >> k & 1) a = up_[k][a];
    if (a == b) return a;
    for (int k = 17; k >= 0; k--) if (up_[k][a] != up_[k][b]) { a = up_[k][a]; b = up_[k][b]; }
    return par[a];
}
int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < n - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        adj[a].push_back(b); adj[b].push_back(a);
    }
    buildTree();
    up_[0][1] = 0;
    for (int v = 2; v <= n; v++) up_[0][v] = par[v];
    for (int k = 1; k < 18; k++)
        for (int v = 1; v <= n; v++) up_[k][v] = up_[k - 1][up_[k - 1][v]];
    vector<int> val(n + 1);
    for (int v = 1; v <= n; v++) val[dfn[v]] = dep[v] + 1;
    build(1, 1, n, val);
    for (int v = 1; v <= n; v++) fa[v] = par[v];
    for (int i = 0; i < m; i++) {
        int op; scanf("%d", &op);
        if (op == 1) { int x; scanf("%d", &x); access(x); }
        else if (op == 2) {
            int x, y; scanf("%d %d", &x, &y);
            int l = lca(x, y);
            int vx = qmax(1, 1, n, dfn[x], dfn[x]);
            int vy = qmax(1, 1, n, dfn[y], dfn[y]);
            int vl = qmax(1, 1, n, dfn[l], dfn[l]);
            printf("%d\n", vx + vy - 2 * vl + 1);
        } else {
            int x; scanf("%d", &x);
            printf("%d\n", qmax(1, 1, n, dfn[x], dfn[x] + sz[x] - 1));
        }
    }
    return 0;
}
