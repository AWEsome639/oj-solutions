#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<int> > adj(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    long long vertices = n;
    for (int step = 1; step <= k; ++step) {
        int N = (int)adj.size();
        long long E = 0;
        for (int u = 0; u < N; ++u) E += adj[u].size();
        E /= 2;
        vertices = E;
        if (step == k) break;
        vector<pair<int, int> > edges;
        for (int u = 0; u < N; ++u) {
            for (size_t t = 0; t < adj[u].size(); ++t) {
                int v = adj[u][t];
                if (u < v) edges.push_back(make_pair(u, v));
            }
        }
        int M = (int)edges.size();
        vector<vector<int> > inc(N);
        for (int e = 0; e < M; ++e) {
            inc[edges[e].first].push_back(e);
            inc[edges[e].second].push_back(e);
        }
        vector<vector<int> > nxt(M);
        for (int u = 0; u < N; ++u) {
            for (size_t a = 0; a < inc[u].size(); ++a) {
                for (size_t b = a + 1; b < inc[u].size(); ++b) {
                    nxt[inc[u][a]].push_back(inc[u][b]);
                    nxt[inc[u][b]].push_back(inc[u][a]);
                }
            }
        }
        adj = move(nxt);
    }
    cout << vertices % MOD << "\n";
    return 0;
}
// Time: O(k * (V + E^2)), Memory: O(V + E)
