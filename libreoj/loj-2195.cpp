#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const long long NINF = -(1LL << 60);

int n, Q;
long long rating[MAXN];
int rel[MAXN];
vector<int> g[MAXN];

int par[MAXN], dep[MAXN], siz[MAXN], heavy[MAXN], head[MAXN], pos[MAXN];
int curPos;

void dfs1(int u, int p) {
    par[u] = p; dep[u] = dep[p] + 1; siz[u] = 1; heavy[u] = 0;
    int best = 0;
    for (int v : g[u]) {
        if (v == p) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (siz[v] > best) { best = siz[v]; heavy[u] = v; }
    }
}

void dfs2(int u, int h) {
    head[u] = h; pos[u] = ++curPos;
    if (heavy[u]) dfs2(heavy[u], h);
    for (int v : g[u]) {
        if (v == par[u] || v == heavy[u]) continue;
        dfs2(v, v);
    }
}

struct Seg {
    vector<int> ls, rs;
    vector<long long> sumv, mxv;
    vector<int> root;
    int C;
    void init(int) {
        C = 100000;
        root.assign(C + 1, 0);
        ls.reserve(MAXN * 20); rs.reserve(MAXN * 20);
        sumv.reserve(MAXN * 20); mxv.reserve(MAXN * 20);
        ls.push_back(0); rs.push_back(0);
        sumv.push_back(0); mxv.push_back(NINF);
    }
    int node() {
        ls.push_back(0); rs.push_back(0);
        sumv.push_back(0); mxv.push_back(NINF);
        return (int)ls.size() - 1;
    }
    int upd(int rt, int l, int r, int p, long long valSum, long long valMx) {
        if (!rt) rt = node();
        if (l == r) { sumv[rt] = valSum; mxv[rt] = valMx; return rt; }
        int mid = (l + r) >> 1;
        if (p <= mid) ls[rt] = upd(ls[rt], l, mid, p, valSum, valMx);
        else rs[rt] = upd(rs[rt], mid + 1, r, p, valSum, valMx);
        sumv[rt] = sumv[ls[rt]] + sumv[rs[rt]];
        mxv[rt] = max(mxv[ls[rt]], mxv[rs[rt]]);
        return rt;
    }
    long long qSum(int rt, int l, int r, int ql, int qr) {
        if (!rt || ql > r || qr < l) return 0;
        if (ql <= l && r <= qr) return sumv[rt];
        int mid = (l + r) >> 1;
        return qSum(ls[rt], l, mid, ql, qr) + qSum(rs[rt], mid + 1, r, ql, qr);
    }
    long long qMx(int rt, int l, int r, int ql, int qr) {
        if (!rt || ql > r || qr < l) return NINF;
        if (ql <= l && r <= qr) return mxv[rt];
        int mid = (l + r) >> 1;
        return max(qMx(ls[rt], l, mid, ql, qr), qMx(rs[rt], mid + 1, r, ql, qr));
    }
    void add(int c, int p, long long val) { root[c] = upd(root[c], 1, n, p, val, val); }
    void remove(int c, int p) { root[c] = upd(root[c], 1, n, p, 0, NINF); }
    long long pathSum(int c, int u, int v) {
        long long ans = 0;
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            ans += qSum(root[c], 1, n, pos[head[u]], pos[u]);
            u = par[head[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        ans += qSum(root[c], 1, n, pos[u], pos[v]);
        return ans;
    }
    long long pathMx(int c, int u, int v) {
        long long ans = NINF;
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            ans = max(ans, qMx(root[c], 1, n, pos[head[u]], pos[u]));
            u = par[head[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        ans = max(ans, qMx(root[c], 1, n, pos[u], pos[v]));
        return ans;
    }
};

Seg seg;

int main() {
    scanf("%d %d", &n, &Q);
    int maxC = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%lld %d", &rating[i], &rel[i]);
        maxC = max(maxC, rel[i]);
    }
    for (int i = 1; i < n; i++) {
        int x, y; scanf("%d %d", &x, &y);
        g[x].push_back(y); g[y].push_back(x);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    seg.init(maxC);
    for (int i = 1; i <= n; i++) seg.add(rel[i], pos[i], rating[i]);
    while (Q--) {
        char op[4]; int x, y;
        scanf("%s %d %d", op, &x, &y);
        if (op[0] == 'C' && op[1] == 'C') {
            seg.remove(rel[x], pos[x]);
            rel[x] = y;
            seg.add(rel[x], pos[x], rating[x]);
        } else if (op[0] == 'C' && op[1] == 'W') {
            rating[x] = y;
            seg.remove(rel[x], pos[x]);
            seg.add(rel[x], pos[x], rating[x]);
        } else if (op[1] == 'S') {
            printf("%lld\n", seg.pathSum(rel[x], x, y));
        } else {
            printf("%lld\n", seg.pathMx(rel[x], x, y));
        }
    }
    return 0;
}
// Time: O((n+Q) log^2 n), Memory: O(n log n)
