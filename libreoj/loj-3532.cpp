#include <bits/stdc++.h>
using namespace std;

struct Desc {
    int lc, rc, cnt, len;
};

Desc concat(const Desc& a, const Desc& b) {
    if (a.len == 0) return b;
    if (b.len == 0) return a;
    Desc r;
    r.lc = a.lc;
    r.rc = b.rc;
    r.len = a.len + b.len;
    r.cnt = a.cnt + b.cnt + (a.rc == b.lc ? 1 : 0);
    return r;
}

Desc rev(const Desc& a) {
    Desc r = a;
    swap(r.lc, r.rc);
    return r;
}

int n, m;
vector<vector<int>> adj;
vector<int> par, dep, sz, heavy, hd, pos;
int cur;

vector<int> lc, rc, cnt, lazy;

void pull(int o) {
    lc[o] = lc[o << 1];
    rc[o] = rc[o << 1 | 1];
    cnt[o] = cnt[o << 1] + cnt[o << 1 | 1] + (rc[o << 1] == lc[o << 1 | 1] ? 1 : 0);
}

void apply(int o, int l, int r, int c) {
    lc[o] = rc[o] = c;
    cnt[o] = (l == r) ? 0 : (r - l);
    lazy[o] = c;
}

void push(int o, int l, int r) {
    if (lazy[o] >= 0) {
        int mid = (l + r) >> 1;
        apply(o << 1, l, mid, lazy[o]);
        apply(o << 1 | 1, mid + 1, r, lazy[o]);
        lazy[o] = -1;
    }
}

void build(int o, int l, int r) {
    lazy[o] = -1;
    if (l == r) {
        lc[o] = rc[o] = l + 1;
        cnt[o] = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    pull(o);
}

void update(int o, int l, int r, int ql, int qr, int c) {
    if (ql <= l && r <= qr) { apply(o, l, r, c); return; }
    push(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(o << 1, l, mid, ql, qr, c);
    if (qr > mid) update(o << 1 | 1, mid + 1, r, ql, qr, c);
    pull(o);
}

Desc query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        Desc d;
        d.lc = lc[o]; d.rc = rc[o]; d.cnt = cnt[o]; d.len = r - l + 1;
        return d;
    }
    push(o, l, r);
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(o << 1, l, mid, ql, qr);
    if (ql > mid) return query(o << 1 | 1, mid + 1, r, ql, qr);
    return concat(query(o << 1, l, mid, ql, qr), query(o << 1 | 1, mid + 1, r, ql, qr));
}

int dfs1(int u, int p) {
    par[u] = p;
    sz[u] = 1;
    int best = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1;
        sz[u] += dfs1(v, u);
        if (sz[v] > best) { best = sz[v]; heavy[u] = v; }
    }
    return sz[u];
}

void dfs2(int u, int h) {
    hd[u] = h;
    pos[u] = ++cur;
    if (heavy[u]) dfs2(heavy[u], h);
    for (int v : adj[u]) {
        if (v == par[u] || v == heavy[u]) continue;
        dfs2(v, v);
    }
}

void pathUpdate(int a, int b, int c) {
    while (hd[a] != hd[b]) {
        if (dep[hd[a]] < dep[hd[b]]) swap(a, b);
        update(1, 1, n, pos[hd[a]], pos[a], c);
        a = par[hd[a]];
    }
    if (dep[a] > dep[b]) swap(a, b);
    update(1, 1, n, pos[a], pos[b], c);
}

int pathQuery(int a, int b) {
    Desc L = {0, 0, 0, 0}, R = {0, 0, 0, 0};
    while (hd[a] != hd[b]) {
        if (dep[hd[a]] < dep[hd[b]]) { swap(a, b); swap(L, R); }
        Desc d = query(1, 1, n, pos[hd[a]], pos[a]);
        L = concat(d, L);
        a = par[hd[a]];
    }
    if (dep[a] > dep[b]) { swap(a, b); swap(L, R); }
    Desc mid = query(1, 1, n, pos[a], pos[b]);
    Desc res = concat(concat(rev(L), mid), R);
    return res.cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        adj.assign(n + 1, {});
        par.assign(n + 1, 0); dep.assign(n + 1, 0); sz.assign(n + 1, 0);
        heavy.assign(n + 1, 0); hd.assign(n + 1, 0); pos.assign(n + 1, 0);
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        cur = 0;
        dfs1(1, 0);
        dfs2(1, 1);
        lc.assign(4 * n + 5, 0); rc.assign(4 * n + 5, 0);
        cnt.assign(4 * n + 5, 0); lazy.assign(4 * n + 5, -1);
        build(1, 1, n);
        int color = 0;
        while (m--) {
            int op, a, b;
            cin >> op >> a >> b;
            if (op == 1) {
                ++color;
                pathUpdate(a, b, color);
            } else {
                cout << pathQuery(a, b) << "\n";
            }
        }
    }
    return 0;
}
// Time: O((n+m) log^2 n), Memory: O(n)
