#include <bits/stdc++.h>
using namespace std;

// BFS to count reachable nodes from start
int bfs(int start, const vector<vector<int>>& adj, int N) {
    vector<bool> visited(N, false);
    queue<int> q;
    visited[start] = true;
    q.push(start);
    int cnt = 1; // start node itself
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                cnt++;
                q.push(v);
            }
        }
    }
    return cnt;
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // 0-based indexing
        adj[a].push_back(b);
    }
    long long ans = 0;
    for (int i = 0; i < N; ++i) {
        ans += bfs(i, adj, N);
    }
    cout << ans << endl;
    return 0;
}
