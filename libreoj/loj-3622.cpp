#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
int n, m;
vector<pair<int,int>> adj[65];
int par[65], pedge[65], depth[65];
void dfs(int u, int p, int e, int d) {
    par[u] = p; pedge[u] = e; depth[u] = d;
    for (auto &pr : adj[u]) {
        if (pr.first == p) continue;
        dfs(pr.first, u, pr.second, d + 1);
    }
}
vector<int> pathEdges(int u, int v) {
    vector<int> res;
    while (depth[u] > depth[v]) { res.push_back(pedge[u]); u = par[u]; }
    while (depth[v] > depth[u]) { res.push_back(pedge[v]); v = par[v]; }
    while (u != v) {
        res.push_back(pedge[u]); res.push_back(pedge[v]);
        u = par[u]; v = par[v];
    }
    return res;
}
struct DSU {
    vector<int> fa;
    DSU(int k) : fa(k + 1) { for (int i = 0; i <= k; i++) fa[i] = i; }
    int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
    bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; fa[a] = b; return true; }
};
long long pw(long long a, long long b) {
    long long r = 1; a %= MOD;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}
int main() {
    long long k;
    scanf("%d %d %lld", &n, &m, &k);
    for (int i = 1; i < n; i++) {
        int a, b; scanf("%d %d", &a, &b);
        adj[a].push_back(make_pair(b, i));
        adj[b].push_back(make_pair(a, i));
    }
    dfs(1, 0, 0, 0);
    vector<vector<int>> paths(m);
    for (int j = 0; j < m; j++) {
        int c, d; scanf("%d %d", &c, &d);
        paths[j] = pathEdges(c, d);
    }
    long long ans = 0;
    int edges = n - 1;
    for (int mask = 0; mask < (1 << m); mask++) {
        DSU dsu(edges);
        int comp = edges;
        for (int j = 0; j < m; j++) {
            if (!(mask >> j & 1)) continue;
            for (size_t t = 1; t < paths[j].size(); t++) {
                if (dsu.unite(paths[j][0], paths[j][t])) comp--;
            }
        }
        long long ways = pw(k, comp);
        int bits = 0;
        for (int j = 0; j < m; j++) if (mask >> j & 1) bits++;
        if (bits & 1) ans = (ans - ways + MOD) % MOD;
        else ans = (ans + ways) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(2^m * m * n), Memory: O(n + m*n)
