#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    int T;
    cin >> T;
    while (T--) {
        int M, N;
        cin >> M >> N;
        vector<string> grid(M);
        for (int i = 0; i < M; ++i) {
            cin >> grid[i];
        }
        vector<vector<bool>> vis(M, vector<bool>(N, false));
        int total_people = 0;
        int room_count = 0;
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < N; ++j) {
                if (!vis[i][j] && (grid[i][j] == '-' || grid[i][j] == '*')) {
                    // New room found
                    ++room_count;
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    vis[i][j] = true;
                    int people_in_room = 0;
                    while (!q.empty()) {
                        int x = q.front().first;
                        int y = q.front().second;
                        q.pop();
                        if (grid[x][y] == '*') ++people_in_room;
                        for (int d = 0; d < 4; ++d) {
                            int nx = x + dx[d];
                            int ny = y + dy[d];
                            if (nx >= 0 && nx < M && ny >= 0 && ny < N) {
                                if (!vis[nx][ny] && (grid[nx][ny] == '-' || grid[nx][ny] == '*')) {
                                    vis[nx][ny] = true;
                                    q.push({nx, ny});
                                }
                            }
                        }
                    }
                    total_people += people_in_room;
                }
            }
        }
        printf("%.2f\n", room_count == 0 ? 0.0 : (double)total_people / room_count);
    }
    return 0;
}
