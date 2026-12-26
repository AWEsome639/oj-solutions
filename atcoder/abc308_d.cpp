#include <bits/stdc++.h>
using namespace std;

// Directions: up, down, left, right
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

// The required sequence
const string snuke = "snuke";

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }

    // visited[i][j][k]: have we visited (i,j) with step mod 5 == k
    vector<vector<vector<bool>>> visited(H, vector<vector<bool>>(W, vector<bool>(5, false)));

    queue<tuple<int, int, int>> q;
    // Start at (0,0), step 0 (snuke[0] = 's')
    if (S[0][0] != snuke[0]) {
        cout << "No\n";
        return 0;
    }
    q.emplace(0, 0, 0);
    visited[0][0][0] = true;

    while (!q.empty()) {
        int x, y, step;
        tie(x, y, step) = q.front();
        q.pop();

        // If reached (H-1, W-1), print Yes
        if (x == H - 1 && y == W - 1) {
            cout << "Yes\n";
            return 0;
        }

        int next_step = (step + 1) % 5;
        char next_char = snuke[next_step];
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
            if (S[nx][ny] != next_char) continue;
            if (visited[nx][ny][next_step]) continue;
            visited[nx][ny][next_step] = true;
            q.emplace(nx, ny, next_step);
        }
    }

    cout << "No\n";
    return 0;
}
