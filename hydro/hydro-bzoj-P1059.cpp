#include <bits/stdc++.h>
using namespace std;

// Check if there exists a permutation of rows and columns
// such that all diagonal elements are 1.
// This is equivalent to finding a perfect matching in a bipartite graph
// where left part is rows, right part is columns, and edge (i,j) exists iff a[i][j]==1.

const int MAXN = 205;
int n;
int a[MAXN][MAXN];
int match[MAXN];
bool vis[MAXN];

// Try to find an augmenting path for row u
bool dfs(int u) {
    for (int v = 0; v < n; ++v) {
        if (a[u][v] && !vis[v]) {
            vis[v] = true;
            if (match[v] == -1 || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                cin >> a[i][j];
        // Hungarian algorithm for maximum bipartite matching
        fill(match, match + n, -1);
        int res = 0;
        for (int u = 0; u < n; ++u) {
            fill(vis, vis + n, false);
            if (dfs(u)) ++res;
        }
        cout << (res == n ? "Yes" : "No") << '\n';
    }
    return 0;
}
