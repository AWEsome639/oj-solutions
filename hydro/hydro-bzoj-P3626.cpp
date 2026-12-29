#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct SegTree {
    int n;
    vector<ll> sum, lazy;
    SegTree(int n) : n(n), sum(4 * n + 4, 0), lazy(4 * n + 4, 0) {}
    void apply(int node, int l, int r, ll v) {
        sum[node] += v * (r - l + 1);
        lazy[node] += v;
    }
    void push(int node, int l, int r) {
        if (lazy[node] != 0 && l != r) {
            int mid = (l + r) >> 1;
            apply(node << 1, l, mid, lazy[node]);
            apply(node << 1 | 1, mid + 1, r, lazy[node]);
            lazy[node] = 0;
        }
    }
    void update(int node, int l, int r, int ql, int qr, ll v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(node, l, r, v); return; }
        push(node, l, r);
        int mid = (l + r) >> 1;
        update(node << 1, l, mid, ql, qr, v);
        update(node << 1 | 1, mid + 1, r, ql, qr, v);
        sum[node] = sum[node << 1] + sum[node << 1 | 1];
    }
    ll query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return sum[node];
        push(node, l, r);
        int mid = (l + r) >> 1;
        return query(node << 1, l, mid, ql, qr) + query(node << 1 | 1, mid + 1, r, ql, qr);
    }
    void update(int l, int r, ll v) { if (l <= r) update(1, 0, n - 1, l, r, v); }
    ll query(int l, int r) { return l <= r ? query(1, 0, n - 1, l, r) : 0; }
};
struct Event { int x, z, idx, sign; };
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    if (!(cin >> n >> q)) return 0;
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int p; cin >> p;
        adj[p].push_back(i);
    }
    vector<int> parent(n, -1), depth(n, 0), sz(n, 1), heavy(n, -1), order;
    order.reserve(n);
    vector<int> st;
    st.push_back(0);
    parent[0] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            parent[v] = u;
            depth[v] = depth[u] + 1;
            st.push_back(v);
        }
    }
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        sz[u] = 1;
        int best = 0;
        for (int v : adj[u]) {
            sz[u] += sz[v];
            if (sz[v] > best) { best = sz[v]; heavy[u] = v; }
        }
    }
    vector<int> head(n), pos(n);
    int timer = 0;
    vector<pair<int,int>> tasks;
    tasks.push_back({0, 0});
    while (!tasks.empty()) {
        pair<int,int> pr = tasks.back(); tasks.pop_back();
        int start = pr.first, h = pr.second;
        int u = start;
        while (u != -1) {
            head[u] = h;
            pos[u] = timer++;
            for (int v : adj[u]) {
                if (v != heavy[u]) tasks.push_back({v, v});
            }
            u = heavy[u];
        }
    }
    SegTree seg(n);
    auto pathUpdate = [&](int u, int v, ll val) {
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            seg.update(pos[head[u]], pos[u], val);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        seg.update(pos[u], pos[v], val);
    };
    auto pathQuery = [&](int u, int v) -> ll {
        ll res = 0;
        while (head[u] != head[v]) {
            if (depth[head[u]] < depth[head[v]]) swap(u, v);
            res += seg.query(pos[head[u]], pos[u]);
            u = parent[head[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        res += seg.query(pos[u], pos[v]);
        return res;
    };
    vector<Event> events;
    events.reserve(2 * q);
    for (int i = 0; i < q; i++) {
        int l, r, z; cin >> l >> r >> z;
        events.push_back({r, z, i, 1});
        if (l - 1 >= 0) events.push_back({l - 1, z, i, -1});
    }
    sort(events.begin(), events.end(), [](const Event &a, const Event &b) { return a.x < b.x; });
    vector<ll> ans(q, 0);
    int cur = 0;
    for (auto &ev : events) {
        while (cur <= ev.x) {
            pathUpdate(0, cur, 1);
            cur++;
        }
        ll res = pathQuery(0, ev.z);
        ans[ev.idx] += ev.sign * res;
    }
    const ll MOD = 201314;
    for (int i = 0; i < q; i++) {
        ll v = ans[i] % MOD;
        if (v < 0) v += MOD;
        cout << v << "\n";
    }
    return 0;
}
