#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    DSU(int n) : p(n + 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

int N, Q;
vector<vector<int>> adj;
vector<int> parent, depth, sz, heavy, top, pos;
int timer;

void dfs1(int u, int p) {
    parent[u] = p;
    depth[u] = depth[p] + 1;
    sz[u] = 1;
    heavy[u] = 0;
    int best = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs1(v, u);
        sz[u] += sz[v];
        if (sz[v] > best) { best = sz[v]; heavy[u] = v; }
    }
}

void dfs2(int u, int t) {
    top[u] = t;
    pos[u] = ++timer;
    if (heavy[u]) dfs2(heavy[u], t);
    for (int v : adj[u]) {
        if (v == parent[u] || v == heavy[u]) continue;
        dfs2(v, v);
    }
}

struct Seg {
    int n;
    vector<long long> sum;
    vector<int> lazy;
    Seg(int n) : n(n), sum(4 * n + 5, 0), lazy(4 * n + 5, -1) {}
    void apply(int node, int l, int r, int val) {
        sum[node] = (long long)val * (r - l + 1);
        lazy[node] = val;
    }
    void push(int node, int l, int r) {
        if (lazy[node] == -1) return;
        int mid = (l + r) / 2;
        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);
        lazy[node] = -1;
    }
    void setRange(int node, int l, int r, int ql, int qr, int val) {
        if (ql <= l && r <= qr) { apply(node, l, r, val); return; }
        push(node, l, r);
        int mid = (l + r) / 2;
        if (ql <= mid) setRange(node * 2, l, mid, ql, qr, val);
        if (qr > mid) setRange(node * 2 + 1, mid + 1, r, ql, qr, val);
        sum[node] = sum[node * 2] + sum[node * 2 + 1];
    }
    long long query(int node, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[node];
        push(node, l, r);
        int mid = (l + r) / 2;
        long long res = 0;
        if (ql <= mid) res += query(node * 2, l, mid, ql, qr);
        if (qr > mid) res += query(node * 2 + 1, mid + 1, r, ql, qr);
        return res;
    }
    void setRange(int l, int r, int val) { if (l <= r) setRange(1, 1, n, l, r, val); }
    long long query(int l, int r) { return l <= r ? query(1, 1, n, l, r) : 0; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> Q;
    vector<array<int,3>> ops(Q);
    for (int i = 0; i < Q; i++) {
        cin >> ops[i][0] >> ops[i][1] >> ops[i][2];
    }
    DSU dsu0(N);
    adj.assign(N + 1, {});
    for (auto &op : ops) {
        if (op[0] == 1 && dsu0.unite(op[1], op[2])) {
            adj[op[1]].push_back(op[2]);
            adj[op[2]].push_back(op[1]);
        }
    }
    parent.assign(N + 1, 0);
    depth.assign(N + 1, 0);
    sz.assign(N + 1, 0);
    heavy.assign(N + 1, 0);
    top.assign(N + 1, 0);
    pos.assign(N + 1, 0);
    timer = 0;
    for (int i = 1; i <= N; i++)
        if (parent[i] == 0) { dfs1(i, 0); dfs2(i, i); }

    Seg seg(N);
    auto paintPath = [&](int u, int v) {
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) swap(u, v);
            seg.setRange(pos[top[u]], pos[u], 1);
            u = parent[top[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        if (u != v) seg.setRange(pos[u] + 1, pos[v], 1);
    };
    auto blackOnPath = [&](int u, int v) -> long long {
        long long res = 0;
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) swap(u, v);
            res += seg.query(pos[top[u]], pos[u]);
            u = parent[top[u]];
        }
        if (depth[u] > depth[v]) swap(u, v);
        if (u != v) res += seg.query(pos[u] + 1, pos[v]);
        return res;
    };
    auto lca = [&](int u, int v) {
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) swap(u, v);
            u = parent[top[u]];
        }
        return depth[u] < depth[v] ? u : v;
    };

    DSU dsu(N);
    for (auto &op : ops) {
        int t = op[0], a = op[1], b = op[2];
        if (t == 1) {
            if (dsu.find(a) != dsu.find(b)) dsu.unite(a, b);
            else paintPath(a, b);
        } else {
            if (dsu.find(a) != dsu.find(b)) {
                cout << -1 << "\n";
            } else {
                int c = lca(a, b);
                long long edges = depth[a] + depth[b] - 2LL * depth[c];
                long long black = blackOnPath(a, b);
                cout << edges - black << "\n";
            }
        }
    }
    return 0;
}
// Time: O(Q log^2 N), Memory: O(N)
