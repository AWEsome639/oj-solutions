#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll NEG_INF = -(1LL << 60);
struct SegTree {
    int n;
    vector<ll> sum, mx;
    SegTree(int n) : n(n), sum(4 * n + 4, 0), mx(4 * n + 4, NEG_INF) {}
    void build(int node, int l, int r, const vector<ll>& a) {
        if (l == r) { sum[node] = mx[node] = a[l]; return; }
        int mid = (l + r) >> 1;
        build(node << 1, l, mid, a);
        build(node << 1 | 1, mid + 1, r, a);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
        mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
    }
    void update(int node, int l, int r, int pos, ll val) {
        if (l == r) { sum[node] = mx[node] = val; return; }
        int mid = (l + r) >> 1;
        if (pos <= mid) update(node << 1, l, mid, pos, val);
        else update(node << 1 | 1, mid + 1, r, pos, val);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
        mx[node] = max(mx[node << 1], mx[node << 1 | 1]);
    }
    pair<ll,ll> query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return {0, NEG_INF};
        if (ql <= l && r <= qr) return {sum[node], mx[node]};
        int mid = (l + r) >> 1;
        auto L = query(node << 1, l, mid, ql, qr);
        auto R = query(node << 1 | 1, mid + 1, r, ql, qr);
        return {L.first + R.first, max(L.second, R.second)};
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<ll> w(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    vector<int> par(n + 1, 0), dep(n + 1, 0), sz(n + 1, 0), heavy(n + 1, 0), order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    par[1] = 0;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            st.push_back(v);
        }
    }
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        sz[u] = 1;
        int bestSize = 0;
        for (int v : adj[u]) {
            if (par[v] != u) continue;
            sz[u] += sz[v];
            if (sz[v] > bestSize) { bestSize = sz[v]; heavy[u] = v; }
        }
    }
    vector<int> head(n + 1), pos(n + 1);
    vector<ll> base(n + 1);
    int timer = 0;
    vector<pair<int,int>> tasks;
    tasks.push_back({1, 1});
    while (!tasks.empty()) {
        auto [start, h] = tasks.back(); tasks.pop_back();
        int u = start;
        while (u != 0) {
            head[u] = h;
            pos[u] = ++timer;
            base[timer] = w[u];
            for (int v : adj[u]) {
                if (par[v] == u && v != heavy[u]) tasks.push_back({v, v});
            }
            u = heavy[u];
        }
    }
    SegTree seg(n);
    seg.build(1, 1, n, base);
    auto pathQuery = [&](int u, int v, bool wantMax) -> ll {
        ll resSum = 0;
        ll resMax = NEG_INF;
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            auto q = seg.query(1, 1, n, pos[head[u]], pos[u]);
            resSum += q.first;
            resMax = max(resMax, q.second);
            u = par[head[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        auto q = seg.query(1, 1, n, pos[u], pos[v]);
        resSum += q.first;
        resMax = max(resMax, q.second);
        return wantMax ? resMax : resSum;
    };
    int q;
    cin >> q;
    while (q--) {
        string op; int u, v;
        cin >> op >> u >> v;
        if (op == "CHANGE") {
            seg.update(1, 1, n, pos[u], (ll)v);
        } else if (op == "QMAX") {
            cout << pathQuery(u, v, true) << "\n";
        } else {
            cout << pathQuery(u, v, false) << "\n";
        }
    }
    return 0;
}
