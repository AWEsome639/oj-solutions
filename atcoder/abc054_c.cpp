#include <bits/stdc++.h>
using namespace std;

// N: number of vertices (2 <= N <= 8)
// M: number of edges
// adj: adjacency list

int main() {
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b; // convert to 0-based index
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // We want to count the number of Hamiltonian paths starting from vertex 1 (index 0)
    // Since N is small, we can use DFS with bitmask to enumerate all possible paths

    int ans = 0;

    // visited: bitmask of visited vertices
    // u: current vertex
    function<void(int, int)> dfs = [&](int u, int visited) {
        if (visited == (1 << N) - 1) {
            // All vertices visited
            ++ans;
            return;
        }
        for (int v : adj[u]) {
            if (!(visited & (1 << v))) {
                dfs(v, visited | (1 << v));
            }
        }
    };

    dfs(0, 1 << 0);

    cout << ans << endl;
    return 0;
}
