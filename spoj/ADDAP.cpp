#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> depth(n + 1, 0), parent(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    parent[1] = 0;
    for (size_t qi = 0; qi < order.size(); ++qi) {
        int u = order[qi];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    vector<long long> c0(n + 1, 0), c1(n + 1, 0);
    while (Q--) {
        int u;
        long long x, y;
        scanf("%d %lld %lld", &u, &x, &y);
        x %= MOD;
        y %= MOD;
        long long v0 = (x - y * depth[u]) % MOD;
        if (v0 < 0) v0 += MOD;
        c0[u] += v0;
        if (c0[u] >= MOD) c0[u] -= MOD;
        c1[u] += y;
        if (c1[u] >= MOD) c1[u] -= MOD;
    }
    vector<long long> P0(n + 1, 0), P1(n + 1, 0);
    for (int u : order) {
        int p = parent[u];
        P0[u] = (c0[u] + (p ? P0[p] : 0)) % MOD;
        P1[u] = (c1[u] + (p ? P1[p] : 0)) % MOD;
    }
    string out;
    for (int u = 1; u <= n; ++u) {
        long long ans = (P0[u] + (long long)depth[u] * P1[u]) % MOD;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
