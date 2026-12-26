#include <bits/stdc++.h>
using namespace std;

// BFS function to compute shortest distances from start node
void bfs(int start, const vector<vector<int>>& adj, vector<int>& dist) {
    int n = adj.size();
    dist.assign(n, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : adj[v]) {
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N1, N2, M;
    cin >> N1 >> N2 >> M;
    int N = N1 + N2;
    vector<vector<int>> adj(N);

    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // 0-based indexing
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Compute distances from node 0 (vertex 1)
    vector<int> dist1;
    bfs(0, adj, dist1);

    // Compute distances from node N-1 (vertex N1+N2)
    vector<int> dist2;
    bfs(N-1, adj, dist2);

    // Find the maximum distance from node 0 to any node in group 1 (0..N1-1)
    int max1 = 0;
    for (int i = 0; i < N1; ++i) {
        if (dist1[i] > max1) max1 = dist1[i];
    }

    // Find the maximum distance from node N-1 to any node in group 2 (N1..N-1)
    int max2 = 0;
    for (int i = N1; i < N; ++i) {
        if (dist2[i] > max2) max2 = dist2[i];
    }

    // The answer is max1 + 1 + max2
    cout << (max1 + 1 + max2) << '\n';

    return 0;
}
