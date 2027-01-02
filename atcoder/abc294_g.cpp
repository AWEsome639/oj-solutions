#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct BIT {
    int n;
    vector<ll> t;
    void init(int nn) { n = nn; t.assign(nn + 2, 0); }
    void add(int i, ll v) { for (; i <= n; i += i & (-i)) t[i] += v; }
    ll q(int i) { ll r = 0; for (; i > 0; i -= i & (-i)) r += t[i]; return r; }
    void rangeAdd(int l, int r, ll v) { if (l > r) return; add(l, v); add(r + 1, -v); }
};
int main(){
    int N;
    scanf("%d", &N);
    vector<vector<pair<int,int>>> adj(N + 1);
    vector<int> eu(N), ev(N);
    vector<ll> ew(N);
    for (int i = 1; i < N; i++) {
        int u, v;
        ll w;
        scanf("%d %d %lld", &u, &v, &w);
        eu[i] = u; ev[i] = v; ew[i] = w;
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    vector<int> par(N + 1, 0), depth(N + 1, 0), pedge(N + 1, 0);
    vector<ll> base(N + 1, 0);
    vector<char> vis(N + 1, 0);
    vector<int> bfs;
    bfs.push_back(1); vis[1] = 1;
    for (size_t h = 0; h < bfs.size(); h++) {
        int v = bfs[h];
        for (auto &pr : adj[v]) {
            int to = pr.first, e = pr.second;
            if (!vis[to]) {
                vis[to] = 1; par[to] = v; depth[to] = depth[v] + 1;
                pedge[to] = e; base[to] = base[v] + ew[e];
                bfs.push_back(to);
            }
        }
    }
    vector<int> tin(N + 1, 0), sz(N + 1, 1), order;
    vector<char> vis2(N + 1, 0);
    vector<int> stk;
    stk.push_back(1);
    while (!stk.empty()) {
        int v = stk.back(); stk.pop_back();
        if (vis2[v]) continue;
        vis2[v] = 1; tin[v] = (int)order.size(); order.push_back(v);
        for (auto &pr : adj[v]) { int to = pr.first; if (!vis2[to] && to != par[v]) stk.push_back(to); }
    }
    for (int i = (int)order.size() - 1; i >= 1; i--) sz[par[order[i]]] += sz[order[i]];
    vector<int> edgeChild(N, 0);
    for (int i = 1; i < N; i++) edgeChild[i] = (par[ev[i]] == eu[i] ? ev[i] : eu[i]);
    const int LOG = 18;
    vector<vector<int>> up(LOG, vector<int>(N + 1, 0));
    for (int i = 1; i <= N; i++) up[0][i] = par[i];
    for (int k = 1; k < LOG; k++) for (int i = 1; i <= N; i++) up[k][i] = up[k - 1][up[k - 1][i]];
    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int d = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++) if (d >> k & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--) if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
        return up[0][u];
    };
    BIT bit;
    bit.init(N + 1);
    int Q;
    scanf("%d", &Q);
    string out;
    char buf[40];
    for (int qi = 0; qi < Q; qi++) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            int i;
            ll w;
            scanf("%d %lld", &i, &w);
            ll d = w - ew[i];
            ew[i] = w;
            int c = edgeChild[i];
            if (d != 0) bit.rangeAdd(tin[c] + 1, tin[c] + sz[c], d);
        } else {
            int u, v;
            scanf("%d %d", &u, &v);
            int l = lca(u, v);
            ll du = base[u] + bit.q(tin[u] + 1);
            ll dv = base[v] + bit.q(tin[v] + 1);
            ll dl = base[l] + bit.q(tin[l] + 1);
            snprintf(buf, sizeof(buf), "%lld\n", du + dv - 2 * dl);
            out += buf;
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
