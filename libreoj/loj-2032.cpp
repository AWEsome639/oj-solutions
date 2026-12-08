// LOJ 2032 「SDOI2016」游戏
// 树链剖分 + 李超线段树 (区间插入直线 / 区间最小值查询)
#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;

static const int MAXN = 100005;
static const long long INIT = 123456789123456789LL;
static const long long INFV = 4000000000000000000LL;

int n, m;
int first_[MAXN], eNxt[MAXN << 1], eTo[MAXN << 1], eW[MAXN << 1], ecnt = 0;
int parent_[MAXN], heavy_[MAXN], sz[MAXN], head_[MAXN], pos_[MAXN], nodeOfPos[MAXN];
int depth_[MAXN];
long long dist_[MAXN], distOfPos[MAXN];
int curPos = 0;

inline void addEdge(int u, int v, int w) {
    eTo[++ecnt] = v; eW[ecnt] = w; eNxt[ecnt] = first_[u]; first_[u] = ecnt;
}

// ---------- 李超线段树 ----------
long long tgA[MAXN << 2], tgB[MAXN << 2], mn[MAXN << 2];

inline long long ev(int p, long long A, long long B) { return A * distOfPos[p] + B; }

void build(int x, int l, int r) {
    tgA[x] = 0; tgB[x] = INIT; mn[x] = INIT;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(x << 1, l, mid);
    build(x << 1 | 1, mid + 1, r);
}

inline void pullNode(int x, int l, int r) {
    long long a = ev(l, tgA[x], tgB[x]), b = ev(r, tgA[x], tgB[x]);
    long long res = a < b ? a : b;
    int L = x << 1, R = L | 1;
    if (mn[L] < res) res = mn[L];
    if (mn[R] < res) res = mn[R];
    mn[x] = res;
}

void addLine(int x, int l, int r, long long A, long long B) {
    int mid = (l + r) >> 1;
    if (ev(mid, A, B) < ev(mid, tgA[x], tgB[x])) {
        long long t = A; A = tgA[x]; tgA[x] = t;
        t = B; B = tgB[x]; tgB[x] = t;
    }
    if (l == r) { mn[x] = ev(l, tgA[x], tgB[x]); return; }
    if (ev(l, A, B) < ev(l, tgA[x], tgB[x])) addLine(x << 1, l, mid, A, B);
    else if (ev(r, A, B) < ev(r, tgA[x], tgB[x])) addLine(x << 1 | 1, mid + 1, r, A, B);
    pullNode(x, l, r);
}

void modify(int x, int l, int r, int ql, int qr, long long A, long long B) {
    if (ql <= l && r <= qr) { addLine(x, l, r, A, B); return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) modify(x << 1, l, mid, ql, qr, A, B);
    if (qr > mid) modify(x << 1 | 1, mid + 1, r, ql, qr, A, B);
    pullNode(x, l, r);
}

long long query(int x, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mn[x];
    int mid = (l + r) >> 1;
    int a = ql > l ? ql : l, b = qr < r ? qr : r;
    long long v1 = ev(a, tgA[x], tgB[x]), v2 = ev(b, tgA[x], tgB[x]);
    long long res = v1 < v2 ? v1 : v2;
    if (ql <= mid) { long long t = query(x << 1, l, mid, ql, qr); if (t < res) res = t; }
    if (qr > mid) { long long t = query(x << 1 | 1, mid + 1, r, ql, qr); if (t < res) res = t; }
    return res;
}

// ---------- 树链剖分 ----------
int order_[MAXN];

void dfs1() {
    // 迭代: 先求 parent/dist/order
    int top = 0;
    order_[top++] = 1; parent_[1] = 0; dist_[1] = 0; depth_[1] = 0;
    for (int i = 0; i < top; i++) {
        int v = order_[i];
        for (int e = first_[v]; e; e = eNxt[e]) {
            int u = eTo[e];
            if (u == parent_[v]) continue;
            parent_[u] = v; dist_[u] = dist_[v] + eW[e]; depth_[u] = depth_[v] + 1;
            order_[top++] = u;
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int v = order_[i];
        sz[v] = 1; heavy_[v] = 0;
        int best = 0;
        for (int e = first_[v]; e; e = eNxt[e]) {
            int u = eTo[e];
            if (u == parent_[v]) continue;
            sz[v] += sz[u];
            if (sz[u] > best) { best = sz[u]; heavy_[v] = u; }
        }
    }
}

static int stk_[MAXN];
void decompose() {
    int top = 0;
    stk_[top++] = 1;
    while (top) {
        int h = stk_[--top];
        int v = h;
        while (v) {
            head_[v] = h;
            pos_[v] = ++curPos;
            nodeOfPos[curPos] = v;
            distOfPos[curPos] = dist_[v];
            for (int e = first_[v]; e; e = eNxt[e]) {
                int u = eTo[e];
                if (u != parent_[v] && u != heavy_[v]) stk_[top++] = u;
            }
            v = heavy_[v];
        }
    }
}

int lca(int u, int v) {
    while (head_[u] != head_[v]) {
        if (depth_[head_[u]] > depth_[head_[v]]) u = parent_[head_[u]];
        else v = parent_[head_[v]];
    }
    return depth_[u] < depth_[v] ? u : v;
}

// 把 u 到 anc (anc 是 u 的祖先, 含两端) 这条路径上插入直线
void insertUp(int u, int anc, long long A, long long B) {
    while (head_[u] != head_[anc]) {
        modify(1, 1, n, pos_[head_[u]], pos_[u], A, B);
        u = parent_[head_[u]];
    }
    modify(1, 1, n, pos_[anc], pos_[u], A, B);
}

long long queryUp(int u, int anc) {
    long long res = INFV;
    while (head_[u] != head_[anc]) {
        long long t = query(1, 1, n, pos_[head_[u]], pos_[u]);
        if (t < res) res = t;
        u = parent_[head_[u]];
    }
    long long t = query(1, 1, n, pos_[anc], pos_[u]);
    if (t < res) res = t;
    return res;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i < n; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dfs1();
    decompose();
    build(1, 1, n);
    for (int i = 0; i < m; i++) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int s, t; long long a, b;
            scanf("%d %d %lld %lld", &s, &t, &a, &b);
            int l = lca(s, t);
            // s -> l : dis = dist[s] - dist[r] -> 值 = -a*dist[r] + (a*dist[s]+b)
            insertUp(s, l, -a, a * dist_[s] + b);
            // t -> l : dis = dist[s] + dist[r] - 2*dist[l] -> 值 = a*dist[r] + (a*(dist[s]-2dist[l])+b)
            insertUp(t, l, a, a * (dist_[s] - 2 * dist_[l]) + b);
        } else {
            int s, t;
            scanf("%d %d", &s, &t);
            int l = lca(s, t);
            long long res = queryUp(s, l);
            long long t2 = queryUp(t, l);
            if (t2 < res) res = t2;
            printf("%lld\n", res);
        }
    }
    return 0;
}
