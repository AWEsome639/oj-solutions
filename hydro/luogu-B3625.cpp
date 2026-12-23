#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> grid;
bool vis[105][105];
int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

bool dfs(int x, int y) {
    if (x == n - 1 && y == m - 1) return true;
    vis[x][y] = true;
    for (int k = 0; k < 4; ++k) {
        int nx = x + dx[k];
        int ny = y + dy[k];
        if (nx >= 0 && nx < n && ny >= 0 && ny < m && !vis[nx][ny] && grid[nx][ny] == '.') {
            if (dfs(nx, ny)) return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    grid.resize(n);
    for (int i = 0; i < n; ++i) cin >> grid[i];
    memset(vis, 0, sizeof(vis));
    if (grid[0][0] == '#' || grid[n-1][m-1] == '#') {
        cout << "No\n";
        return 0;
    }
    if (dfs(0, 0)) cout << "Yes\n";
    else cout << "No\n";
    return 0;
}
