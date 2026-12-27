#include <bits/stdc++.h>
using namespace std;

// BFS function to find shortest path from 1 to n
int bfs(int n, const vector<vector<int>>& adj) {
    vector<int> dist(n + 1, -1); // distance from node 1
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist[n];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int X, Y;
            cin >> X >> Y;
            adj[X].push_back(Y);
            adj[Y].push_back(X);
        }
        cout << bfs(N, adj) << '\n';
    }
    return 0;
}
