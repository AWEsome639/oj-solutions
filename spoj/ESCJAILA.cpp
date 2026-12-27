#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dr[4] = {-1, 1, 0, 0};
const int dc[4] = {0, 0, -1, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == -1 && M == -1) break;

        vector<string> grid(N);
        int sr = -1, sc = -1;
        for (int i = 0; i < N; ++i) {
            cin >> grid[i];
            for (int j = 0; j < M; ++j) {
                if (grid[i][j] == 'H') {
                    sr = i;
                    sc = j;
                }
            }
        }

        // visited[r][c][open]: open=0(closed), 1(open)
        bool visited[100][100][2] = {};
        queue<tuple<int, int, int, int>> q;
        // (row, col, doors_open, dist)
        q.emplace(sr, sc, 0, 0);
        visited[sr][sc][0] = true;

        int ans = -1;
        while (!q.empty()) {
            int r, c, open, dist;
            tie(r, c, open, dist) = q.front();
            q.pop();

            // Check if at boundary cell
            if (r == 0 || r == N-1 || c == 0 || c == M-1) {
                ans = dist + 1;
                break;
            }

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= N || nc < 0 || nc >= M) continue;
                char cell = grid[nr][nc];
                if (cell == 'W') continue;
                if (cell == 'D' && open == 0) continue;

                int nopen = open;
                if (cell == 'O') nopen = 1;
                if (cell == 'C') nopen = 0;

                if (!visited[nr][nc][nopen]) {
                    visited[nr][nc][nopen] = true;
                    q.emplace(nr, nc, nopen, dist + 1);
                }
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
