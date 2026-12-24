#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<vector<char>> adj(N + 1, vector<char>(N + 1, 0));
    for (int i = 0; i < M; ++i) { int u, v; cin >> u >> v; adj[u][v] = adj[v][u] = 1; }
    long long ans = 0;
    for (int a = 1; a <= N; ++a)
        for (int b = a + 1; b <= N; ++b) {
            if (!adj[a][b]) continue;
            for (int c = b + 1; c <= N; ++c)
                if (adj[b][c] && adj[c][a]) ++ans;
        }
    cout << ans << "\n";
    return 0;
}
