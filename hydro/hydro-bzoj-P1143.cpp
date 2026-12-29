#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int> > reach(n, vector<int>(n, 0));
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        --u; --v;
        if (u != v) reach[u][v] = 1;
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            if (reach[i][k])
                for (int j = 0; j < n; j++)
                    if (reach[k][j]) reach[i][j] = 1;
    // bipartite matching left i -> right j if reach[i][j]
    vector<int> matchR(n, -1), matchL(n, -1);
    int matching = 0;
    for (int i = 0; i < n; i++) {
        vector<char> vis(n, 0);
        // iterative Kuhn via recursion depth <= n (n<=100)
        function<bool(int)> dfs = [&](int u) -> bool {
            for (int v = 0; v < n; v++) {
                if (reach[u][v] && !vis[v]) {
                    vis[v] = 1;
                    if (matchR[v] == -1 || dfs(matchR[v])) {
                        matchR[v] = u; matchL[u] = v;
                        return true;
                    }
                }
            }
            return false;
        };
        if (dfs(i)) matching++;
    }
    cout << n - matching << "\n";
    return 0;
}
