#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, D;
    cin >> H >> W >> D;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }

    // visited[i][j] == true if (i,j) is humidified
    vector<vector<bool>> visited(H, vector<bool>(W, false));
    queue<pair<pair<int, int>, int>> q; // ((i, j), dist)

    // Initialize queue with all humidifiers
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (S[i][j] == 'H') {
                visited[i][j] = true;
                q.push({{i, j}, 0});
            }
        }
    }

    // BFS from all humidifiers
    while (!q.empty()) {
        int x = q.front().first.first;
        int y = q.front().first.second;
        int d = q.front().second;
        q.pop();
        if (d == D) continue;
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
            if (S[nx][ny] == '#') continue;
            if (!visited[nx][ny]) {
                visited[nx][ny] = true;
                q.push({{nx, ny}, d + 1});
            }
        }
    }

    // Count humidified floor cells ('.' or 'H')
    int ans = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (visited[i][j] && (S[i][j] == '.' || S[i][j] == 'H')) {
                ++ans;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
