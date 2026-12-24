#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

int main() {
    // Read input
    string S[2];
    cin >> S[0] >> S[1];

    // Mark black squares
    bool black[2][2];
    vector<pair<int, int>> blacks;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            black[i][j] = (S[i][j] == '#');
            if (black[i][j]) blacks.emplace_back(i, j);
        }
    }

    // BFS from the first black square
    queue<pair<int, int>> q;
    bool visited[2][2] = {};
    if (!blacks.empty()) {
        q.push(blacks[0]);
        visited[blacks[0].first][blacks[0].second] = true;
    }
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second;
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int nx = x + dx[d], ny = y + dy[d];
            if (0 <= nx && nx < 2 && 0 <= ny && ny < 2) {
                if (black[nx][ny] && !visited[nx][ny]) {
                    visited[nx][ny] = true;
                    q.emplace(nx, ny);
                }
            }
        }
    }

    // Check if all black squares are visited
    bool ok = true;
    for (auto p : blacks) {
        if (!visited[p.first][p.second]) ok = false;
    }
    cout << (ok ? "Yes" : "No") << endl;
    return 0;
}
