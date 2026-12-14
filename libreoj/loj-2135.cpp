#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int LOG = 18;

int n, Q;
vector<vector<pair<int, ll>>> adj;
vector<int> parent, depth, tin, tout;
vector<ll> distRoot;
vector<vector<int>> up;
int timer = 0;

struct Fenwick {
    int n;
    vector<ll> t;
    Fenwick(int n) : n(n), t(n + 2, 0) {}
    void add(int p, ll v) { for (; p <= n; p += p & -p) t[p] += v; }
    ll sum(int p) { ll r = 0; for (; p > 0; p -= p & -p) r += t[p]; return r; }
    ll range(int l, int r) { return sum(r) - sum(l - 1); }
};

void build() {
    parent.assign(n + 1, 0);
    depth.assign(n + 1, 0);
    distRoot.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    vector<int> st;
    st.push_back(1);
    parent[1] = 0;
    vector<int> iter(n + 1, 0);
    tin[1] = ++timer;
    while (!st.empty()) {
        int u = st.back();
        if (iter[u] < (int)adj[u].size()) {
            auto v = adj[u][iter[u]++];
            if (v.first == parent[u]) continue;
            parent[v.first] = u;
            depth[v.first] = depth[u] + 1;
            distRoot[v.first] = distRoot[u] + v.second;
            tin[v.first] = ++timer;
            st.push_back(v.first);
        } else {
            tout[u] = timer;
            st.pop_back();
        }
    }
    up.assign(LOG, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i) up[0][i] = parent[i];
    for (int k = 1; k < LOG; ++k)
        for (int i = 1; i <= n; ++i)
            up[k][i] = up[k - 1][up[k - 1][i]];
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int diff = depth[a] - depth[b];
    for (int k = 0; k < LOG; ++k) if (diff >> k & 1) a = up[k][a];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return parent[a];
}

ll dist(int a, int b) {
    int c = lca(a, b);
    return distRoot[a] + distRoot[b] - 2 * distRoot[c];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> Q;
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; ++i) {
        int a, b; ll c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    build();
    Fenwick fw(n);
    ll W = 0, cost = 0;
    int med = 1;
    while (Q--) {
        int u; ll e;
        cin >> u >> e;
        fw.add(tin[u], e);
        W += e;
        cost += e * dist(med, u);
        while (true) {
            int nxt = -1;
            ll side = 0, w = 0;
            for (auto &vd : adj[med]) {
                int v = vd.first;
                ll s;
                if (parent[v] == med) s = fw.range(tin[v], tout[v]);
                else if (parent[med] == v) s = W - fw.range(tin[med], tout[med]);
                else continue;
                if (s * 2 > W) { nxt = v; side = s; w = vd.second; break; }
            }
            if (nxt == -1) break;
            cost += W * w - 2 * side * w;
            med = nxt;
        }
        cout << cost << '\n';
    }
    return 0;
}
// Time: O(Q log n + Q * depth), Memory: O(n log n)
