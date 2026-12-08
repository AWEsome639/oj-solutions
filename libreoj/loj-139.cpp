// LOJ-139 树链剖分
// n,m ≤ 1e5。五种操作：换根 / 路径加 / 子树加 / 路径和 / 子树和。
// 做法：固定以 1 为根做 HLD；路径询问与根无关，子树询问按「当前根」分类讨论
//       （u==root 取全树；root 不在 u 子树内取正常子树；否则取全树减去
//         u 到 root 路径上的第一个儿子 c 的子树）。
#include <cstdio>
#include <vector>
using namespace std;

static const int N = 100005;
int n;
long long val[N];
vector<int> g[N];
int fa[N], depN[N], sz[N], son[N], top[N], pos[N], rpos[N], timerN = 0;
int ord[N];

// ---------- 线段树：区间加、区间和 ----------
long long sum[N << 2], lazy[N << 2];

void build(int p, int l, int r) {
    if (l == r) { sum[p] = val[rpos[l]]; return; }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    sum[p] = sum[p << 1] + sum[p << 1 | 1];
}

static inline void applyTag(int p, int l, int r, long long k) {
    sum[p] += k * (long long)(r - l + 1);
    lazy[p] += k;
}

static inline void pushDown(int p, int l, int r) {
    if (lazy[p] && l != r) {
        int mid = (l + r) >> 1;
        applyTag(p << 1, l, mid, lazy[p]);
        applyTag(p << 1 | 1, mid + 1, r, lazy[p]);
        lazy[p] = 0;
    }
}

void update(int p, int l, int r, int ql, int qr, long long k) {
    if (ql <= l && r <= qr) { applyTag(p, l, r, k); return; }
    pushDown(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(p << 1, l, mid, ql, qr, k);
    if (qr > mid) update(p << 1 | 1, mid + 1, r, ql, qr, k);
    sum[p] = sum[p << 1] + sum[p << 1 | 1];
}

long long query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sum[p];
    pushDown(p, l, r);
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += query(p << 1, l, mid, ql, qr);
    if (qr > mid) res += query(p << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

static inline void rangeAdd(int l, int r, long long k) {
    if (l > r) return;
    update(1, 1, n, l, r, k);
}
static inline long long rangeSum(int l, int r) {
    if (l > r) return 0;
    return query(1, 1, n, l, r);
}

// ---------- HLD ----------
void pathAdd(int u, int v, long long k) {
    while (top[u] != top[v]) {
        if (depN[top[u]] < depN[top[v]]) { int tmp = u; u = v; v = tmp; }
        rangeAdd(pos[top[u]], pos[u], k);
        u = fa[top[u]];
    }
    if (depN[u] > depN[v]) { int tmp = u; u = v; v = tmp; }
    rangeAdd(pos[u], pos[v], k);
}

long long pathSum(int u, int v) {
    long long res = 0;
    while (top[u] != top[v]) {
        if (depN[top[u]] < depN[top[v]]) { int tmp = u; u = v; v = tmp; }
        res += rangeSum(pos[top[u]], pos[u]);
        u = fa[top[u]];
    }
    if (depN[u] > depN[v]) { int tmp = u; u = v; v = tmp; }
    res += rangeSum(pos[u], pos[v]);
    return res;
}

static inline bool isAnc(int u, int v) {   // u 是 v 的祖先（含自身）
    return pos[u] <= pos[v] && pos[v] < pos[u] + sz[u];
}

static int childOnPath(int u, int root) {  // u 是 root 的祖先且 u != root
    while (top[root] != top[u]) {
        if (fa[top[root]] == u) return top[root];
        root = fa[top[root]];
    }
    return rpos[pos[u] + 1];              // 同一条重链上，下一个点即 u 的重儿子
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &val[i]);
    for (int i = 2; i <= n; i++) {
        int f;
        scanf("%d", &f);
        fa[i] = f;
        g[f].push_back(i);
        g[i].push_back(f);
    }

    // 迭代 DFS 求父子/深度/遍历序（避免 n=1e5 递归爆栈）
    static int stk[N];
    int cnt = 0, sp = 0;
    fa[1] = 0; depN[1] = 1;
    stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        ord[cnt++] = u;
        for (size_t j = 0; j < g[u].size(); j++) {
            int v = g[u][j];
            if (v == fa[u]) continue;
            fa[v] = u;
            depN[v] = depN[u] + 1;
            stk[sp++] = v;
        }
    }
    for (int i = 1; i <= n; i++) { sz[i] = 1; son[i] = 0; }
    for (int i = n - 1; i >= 0; i--) {
        int u = ord[i];
        if (u == 1) continue;
        int p = fa[u];
        sz[p] += sz[u];
        if (son[p] == 0 || sz[u] > sz[son[p]]) son[p] = u;
    }

    // 迭代剖分：沿重链走，轻儿子入栈
    int sp2 = 0;
    static int su[N], stp[N];
    su[sp2] = 1; stp[sp2] = 1; sp2++;
    while (sp2) {
        --sp2;
        int u = su[sp2], tp = stp[sp2];
        int x = u;
        while (x) {
            top[x] = tp;
            pos[x] = ++timerN;
            rpos[timerN] = x;
            for (size_t j = 0; j < g[x].size(); j++) {
                int v = g[x][j];
                if (v != fa[x] && v != son[x]) {
                    su[sp2] = v; stp[sp2] = v; sp2++;
                }
            }
            x = son[x];
        }
    }

    build(1, 1, n);

    int q;
    if (scanf("%d", &q) != 1) return 0;
    int root = 1;

    for (int i = 0; i < q; i++) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int u;
            scanf("%d", &u);
            root = u;
        } else if (op == 2) {
            int u, v; long long k;
            scanf("%d %d %lld", &u, &v, &k);
            pathAdd(u, v, k);
        } else if (op == 3) {
            int u; long long k;
            scanf("%d %lld", &u, &k);
            if (u == root) {
                rangeAdd(1, n, k);
            } else if (!isAnc(u, root)) {
                rangeAdd(pos[u], pos[u] + sz[u] - 1, k);
            } else {
                int c = childOnPath(u, root);
                rangeAdd(1, pos[c] - 1, k);
                rangeAdd(pos[c] + sz[c], n, k);
            }
        } else if (op == 4) {
            int u, v;
            scanf("%d %d", &u, &v);
            printf("%lld\n", pathSum(u, v));
        } else {
            int u;
            scanf("%d", &u);
            long long ans;
            if (u == root) {
                ans = rangeSum(1, n);
            } else if (!isAnc(u, root)) {
                ans = rangeSum(pos[u], pos[u] + sz[u] - 1);
            } else {
                int c = childOnPath(u, root);
                ans = rangeSum(1, n) - rangeSum(pos[c], pos[c] + sz[c] - 1);
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}
