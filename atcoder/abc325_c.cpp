#include <bits/stdc++.h>
using namespace std;

// Directions: 8-connected (horizontal, vertical, diagonal)
const int dx[8] = {-1,-1,-1,0,0,1,1,1};
const int dy[8] = {-1,0,1,-1,1,-1,0,1};

int main() {
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];

    vector<vector<bool>> visited(H, vector<bool>(W, false));
    int ans = 0;

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (S[i][j] == '#' && !visited[i][j]) {
                // BFS to mark all connected sensors
                queue<pair<int,int>> q;
                q.push({i,j});
                visited[i][j] = true;
                while (!q.empty()) {
                    int x = q.front().first, y = q.front().second;
                    q.pop();
                    for (int d = 0; d < 8; ++d) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (nx >= 0 && nx < H && ny >= 0 && ny < W) {
                            if (S[nx][ny] == '#' && !visited[nx][ny]) {
                                visited[nx][ny] = true;
                                q.push({nx, ny});
                            }
                        }
                    }
                }
                ++ans;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
