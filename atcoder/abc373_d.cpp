#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<vector<pair<int, long long>>> adj(N + 1);
    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, -w});
    }

    vector<long long> x(N + 1, 0);
    vector<bool> visited(N + 1, false);

    for (int i = 1; i <= N; i++) {
        if (visited[i]) continue;
        visited[i] = true;
        x[i] = 0;
        queue<int> q;
        q.push(i);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &e : adj[u]) {
                int v = e.first;
                long long w = e.second;
                if (!visited[v]) {
                    visited[v] = true;
                    x[v] = x[u] + w;
                    q.push(v);
                }
            }
        }
    }

    for (int i = 1; i <= N; i++) {
        cout << x[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
