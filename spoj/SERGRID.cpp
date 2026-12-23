#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    string s;
    for (int i = 0; i < n; ++i) {
        cin >> s;
        for (int j = 0; j < m; ++j) {
            grid[i][j] = s[j] - '0';
        }
    }

    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int, int>> q;
    dist[0][0] = 0;
    q.push({0, 0});

    while (!q.empty()) {
        int x = q.front().first, y = q.front().second;
        q.pop();
        int k = grid[x][y];
        if (k == 0) continue; // Can't move from here
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d] * k;
            int ny = y + dy[d] * k;
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }

    cout << dist[n-1][m-1] << endl;
    return 0;
}
