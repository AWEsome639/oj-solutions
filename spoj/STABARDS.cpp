#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    while (cin >> M >> N) {
        if (M == 0 && N == 0) break;

        vector<string> mat(M);
        for (int i = 0; i < M; ++i) cin >> mat[i];

        vector<int> g(N);
        for (int i = 0; i < N; ++i) cin >> g[i];

        // Build bipartite graph: left = donor role (0..N-1), right = combinator role (0..N-1)
        vector<vector<int>> adj(N);
        for (int u = 0; u < N; ++u) {
            for (int v = 0; v < N; ++v) {
                if (u != v && mat[g[u]][g[v]] == 'D') {
                    adj[u].push_back(v);
                }
            }
        }

        // Kuhn's algorithm for maximum bipartite matching
        vector<int> matchR(N, -1);
        int result = 0;

        function<bool(int, vector<bool>&)> dfs = [&](int u, vector<bool>& seen) -> bool {
            for (int v : adj[u]) {
                if (!seen[v]) {
                    seen[v] = true;
                    if (matchR[v] == -1 || dfs(matchR[v], seen)) {
                        matchR[v] = u;
                        return true;
                    }
                }
            }
            return false;
        };

        for (int u = 0; u < N; ++u) {
            vector<bool> seen(N, false);
            if (dfs(u, seen)) ++result;
        }

        cout << result << "\n";
    }

    return 0;
}
