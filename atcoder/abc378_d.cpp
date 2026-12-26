#include <bits/stdc++.h>
using namespace std;

int H, W, K;
vector<string> S;
long long ans = 0;

void dfs(int r, int c, int steps, vector<vector<bool>>& vis) {
    if (steps == K) {
        ans++;
        return;
    }
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d];
        int nc = c + dc[d];
        if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
        if (S[nr][nc] == '#') continue;
        if (vis[nr][nc]) continue;
        vis[nr][nc] = true;
        dfs(nr, nc, steps + 1, vis);
        vis[nr][nc] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> H >> W >> K;
    S.resize(H);
    for (int i = 0; i < H; i++) cin >> S[i];
    vector<vector<bool>> vis(H, vector<bool>(W, false));
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (S[i][j] == '.') {
                vis[i][j] = true;
                dfs(i, j, 0, vis);
                vis[i][j] = false;
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
