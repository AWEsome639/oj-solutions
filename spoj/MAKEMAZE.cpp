#include <bits/stdc++.h>
using namespace std;

// Directions for BFS traversal
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};

// Function to check if a cell is within bounds and valid
bool isValid(int x, int y, int m, int n, const vector<string>& maze, vector<vector<bool>>& visited) {
    return x >= 0 && x < m && y >= 0 && y < n && maze[x][y] == '.' && !visited[x][y];
}

// BFS to check if there is a path between two points
bool bfs(int sx, int sy, int ex, int ey, int m, int n, const vector<string>& maze) {
    vector<vector<bool>> visited(m, vector<bool>(n, false));
    queue<pair<int, int>> q;
    q.push({sx, sy});
    visited[sx][sy] = true;

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        if (x == ex && y == ey) return true;

        for (int i = 0; i < 4; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (isValid(nx, ny, m, n, maze, visited)) {
                visited[nx][ny] = true;
                q.push({nx, ny});
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int m, n;
        cin >> m >> n;

        vector<string> maze(m);
        for (int i = 0; i < m; ++i) {
            cin >> maze[i];
        }

        vector<pair<int, int>> openings;

        // Find all openings on the boundary, counting each boundary cell once
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if ((i == 0 || i == m - 1 || j == 0 || j == n - 1) && maze[i][j] == '.') {
                    openings.emplace_back(i, j);
                }
            }
        }

        // A valid maze must have exactly two openings
        if (openings.size() != 2) {
            cout << "invalid\n";
            continue;
        }

        // Check if there is a path between the two openings
        auto [sx, sy] = openings[0];
        auto [ex, ey] = openings[1];
        if (bfs(sx, sy, ex, ey, m, n, maze)) {
            cout << "valid\n";
        } else {
            cout << "invalid\n";
        }
    }

    return 0;
}
