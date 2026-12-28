#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<pair<int,int>>> adj(N);
    for (int i = 0; i < N - 1; i++) {
        int a, b, w;
        cin >> a >> b >> w; --a; --b;
        adj[a].push_back({b, w});
        adj[b].push_back({a, w});
    }
    vector<int> parent(N, -1), pweight(N, 0), order;
    order.reserve(N);
    vector<int> st; st.push_back(0); parent[0] = -2;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (auto& e : adj[u]) if (parent[e.first] == -1) {
            parent[e.first] = u; pweight[e.first] = e.second; st.push_back(e.first);
        }
    }
    vector<long long> f(N, 1);
    long long ans = 0;
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long acc = 1;
        for (auto& e : adj[u]) {
            int v = e.first;
            if (v == parent[u]) continue;
            long long branch = (long long)e.second * f[v] % MOD;
            ans = (ans + acc * branch) % MOD;
            acc += branch;
            if (acc >= MOD) acc -= MOD;
        }
        f[u] = acc;
    }
    cout << ans % MOD << '\n';
    return 0;
}
