#include <bits/stdc++.h>
using namespace std;

const int MAXN = 30005;
int n, q;
vector<int> g[MAXN];
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN], top[MAXN], pos[MAXN];
int val[MAXN], arr[MAXN];
int dfn = 0;

struct Seg {
    int sum[MAXN * 4], mx[MAXN * 4];
    void build(int o, int l, int r) {
        if (l == r) { sum[o] = mx[o] = arr[l]; return; }
        int mid = (l + r) / 2;
        build(o << 1, l, mid);
        build(o << 1 | 1, mid + 1, r);
        sum[o] = sum[o << 1] + sum[o << 1 | 1];
        mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
    }
    void upd(int o, int l, int r, int p, int v) {
        if (l == r) { sum[o] = mx[o] = v; return; }
        int mid = (l + r) / 2;
        if (p <= mid) upd(o << 1, l, mid, p, v);
        else upd(o << 1 | 1, mid + 1, r, p, v);
        sum[o] = sum[o << 1] + sum[o << 1 | 1];
        mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
    }
    int qsum(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[o];
        int mid = (l + r) / 2, res = 0;
        if (ql <= mid) res += qsum(o << 1, l, mid, ql, qr);
        if (qr > mid) res += qsum(o << 1 | 1, mid + 1, r, ql, qr);
        return res;
    }
    int qmax(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mx[o];
        int mid = (l + r) / 2, res = INT_MIN;
        if (ql <= mid) res = max(res, qmax(o << 1, l, mid, ql, qr));
        if (qr > mid) res = max(res, qmax(o << 1 | 1, mid + 1, r, ql, qr));
        return res;
    }
} T;

void dfs1(int u, int f) {
    fa[u] = f; dep[u] = dep[f] + 1; siz[u] = 1; son[u] = 0;
    for (size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (son[u] == 0 || siz[v] > siz[son[u]]) son[u] = v;
    }
}
void dfs2(int u, int t) {
    top[u] = t; pos[u] = ++dfn; arr[dfn] = val[u];
    if (son[u]) dfs2(son[u], t);
    for (size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i];
        if (v == fa[u] || v == son[u]) continue;
        dfs2(v, v);
    }
}
int querySum(int u, int v) {
    int res = 0;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        res += T.qsum(1, 1, n, pos[top[u]], pos[u]);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    res += T.qsum(1, 1, n, pos[u], pos[v]);
    return res;
}
int queryMax(int u, int v) {
    int res = INT_MIN;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        res = max(res, T.qmax(1, 1, n, pos[top[u]], pos[u]));
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    res = max(res, T.qmax(1, 1, n, pos[u], pos[v]));
    return res;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; ++i) {
        int a, b; scanf("%d %d", &a, &b);
        g[a].push_back(b); g[b].push_back(a);
    }
    for (int i = 1; i <= n; ++i) scanf("%d", &val[i]);
    dfs1(1, 0); dfs2(1, 1);
    T.build(1, 1, n);
    scanf("%d", &q);
    char op[10];
    while (q--) {
        scanf("%s", op);
        if (op[0] == 'C') {
            int u, t; scanf("%d %d", &u, &t);
            T.upd(1, 1, n, pos[u], t);
        } else if (op[1] == 'S') {
            int u, v; scanf("%d %d", &u, &v);
            printf("%d\n", querySum(u, v));
        } else {
            int u, v; scanf("%d %d", &u, &v);
            printf("%d\n", queryMax(u, v));
        }
    }
    return 0;
}
// Time: O((n+q) log^2 n), Memory: O(n)
