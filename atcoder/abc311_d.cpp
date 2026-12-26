#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> S(N);
    for (int i = 0; i < N; ++i) cin >> S[i];
    vector<vector<unsigned char>> touched(N, vector<unsigned char>(M, 0));
    vector<vector<unsigned char>> queued(N, vector<unsigned char>(M, 0));
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    queue<pair<int, int>> q;
    q.push({1, 1});
    queued[1][1] = 1;
    touched[1][1] = 1;
    while (!q.empty()) {
        auto cur = q.front();
        q.pop();
        int x = cur.first, y = cur.second;
        for (int d = 0; d < 4; ++d) {
            int nx = x, ny = y;
            while (S[nx + dx[d]][ny + dy[d]] == '.') {
                nx += dx[d];
                ny += dy[d];
                touched[nx][ny] = 1;
            }
            // Only a cell where the player bumps into a rock is a legal new start.
            if (!queued[nx][ny]) {
                queued[nx][ny] = 1;
                q.push({nx, ny});
            }
        }
    }
    int ans = 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            ans += touched[i][j];
    cout << ans << '\n';
    return 0;
}
