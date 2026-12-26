#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    
    vector<vector<int>> adj(N + 1);
    vector<int> to1; // vertices with edge to 1
    
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        if (b == 1) {
            to1.push_back(a);
        }
    }
    
    // BFS from vertex 1
    vector<int> dist(N + 1, -1);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    
    int ans = -1;
    for (int v : to1) {
        if (dist[v] != -1) {
            int cycle_len = dist[v] + 1;
            if (ans == -1 || cycle_len < ans) {
                ans = cycle_len;
            }
        }
    }
    
    printf("%d\n", ans);
    return 0;
}
