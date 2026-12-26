#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, S, T;
    scanf("%d %d %d %d", &N, &M, &S, &T);
    
    vector<vector<int>> adj(N + 1);
    vector<int> minNeighbor(N + 1, N + 1);
    
    for (int i = 0; i < M; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        if (b < minNeighbor[a]) minNeighbor[a] = b;
    }
    
    vector<int> dist(N + 1, -1);
    vector<char> used(N + 1, false);
    deque<int> dq;
    dist[S] = 0;
    dq.push_back(S);
    
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        if (used[u]) continue;
        used[u] = true;
        
        // Free move to smallest neighbor
        if (minNeighbor[u] <= N) {
            int v = minNeighbor[u];
            if (dist[v] == -1 || dist[v] > dist[u]) {
                dist[v] = dist[u];
                dq.push_front(v);
            }
        }
        
        // Paid moves to all neighbors
        for (int v : adj[u]) {
            if (dist[v] == -1 || dist[v] > dist[u] + 1) {
                dist[v] = dist[u] + 1;
                dq.push_back(v);
            }
        }
    }
    
    printf("%d\n", dist[T]);
    return 0;
}
