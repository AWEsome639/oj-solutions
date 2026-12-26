#include <bits/stdc++.h>
using namespace std;

// Maximum number of towns
const int MAXN = 10;

// Adjacency matrix to store road lengths
int adj[MAXN][MAXN];

int N, M;

int dfs(int u, int visited, int curr_len) {
    int res = curr_len;
    for (int v = 0; v < N; ++v) {
        if (!(visited & (1 << v)) && adj[u][v] > 0) {
            // Visit v
            res = max(res, dfs(v, visited | (1 << v), curr_len + adj[u][v]));
        }
    }
    return res;
}

int main() {
    // Input
    cin >> N >> M;
    memset(adj, 0, sizeof(adj));
    for (int i = 0; i < M; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        --a; --b; // 0-based indexing
        adj[a][b] = c;
        adj[b][a] = c;
    }

    int ans = 0;
    // Try starting from every town
    for (int start = 0; start < N; ++start) {
        ans = max(ans, dfs(start, 1 << start, 0));
    }
    cout << ans << endl;
    return 0;
}
