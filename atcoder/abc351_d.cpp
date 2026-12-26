#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    if (!(cin >> H >> W)) return 0;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) cin >> S[i];
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    vector<vector<unsigned char>> blocked(H, vector<unsigned char>(W, 0));
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            if (S[i][j] == '#') {
                blocked[i][j] = 1;
                for (int d = 0; d < 4; ++d) {
                    int ni = i + dx[d], nj = j + dy[d];
                    if (ni >= 0 && ni < H && nj >= 0 && nj < W) blocked[ni][nj] = 1;
                }
            }
    vector<vector<unsigned char>> vis(H, vector<unsigned char>(W, 0));
    vector<int> mark((size_t)H * W, 0);
    vector<int> q;
    q.reserve((size_t)H * W);
    int ans = 0, cid = 0;
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j) {
            if (S[i][j] != '.') continue;
            if (blocked[i][j]) {
                ans = max(ans, 1);
                continue;
            }
            if (vis[i][j]) continue;
            ++cid;
            int compSize = 0, border = 0;
            q.clear();
            q.push_back(i * W + j);
            vis[i][j] = 1;
            for (size_t head = 0; head < q.size(); ++head) {
                int id = q[head];
                int x = id / W, y = id % W;
                ++compSize;
                for (int d = 0; d < 4; ++d) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
                    if (S[nx][ny] != '.') continue;
                    if (blocked[nx][ny]) {
                        int nid = nx * W + ny;
                        if (mark[nid] != cid) {
                            mark[nid] = cid;
                            ++border;
                        }
                    } else if (!vis[nx][ny]) {
                        vis[nx][ny] = 1;
                        q.push_back(nx * W + ny);
                    }
                }
            }
            ans = max(ans, compSize + border);
        }
    cout << ans << '\n';
    return 0;
}
