#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; i++) cin >> S[i];

    int si = -1, sj = -1, gi = -1, gj = -1;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (S[i][j] == 'S') { si = i; sj = j; }
            else if (S[i][j] == 'G') { gi = i; gj = j; }
        }
    }

    // dist[i][j][p]: min moves to reach (i,j) where p=0 means next move must be vertical,
    // p=1 means next move must be horizontal.
    const int INF = 1e9;
    vector<vector<array<int,2>>> dist(H, vector<array<int,2>>(W, {INF, INF}));

    // BFS with 0-1 weights? No, all edges cost 1. Use deque BFS (standard BFS).
    // State: (i, j, p). From (i,j,p=0) we move vertically to (i',j,1).
    // From (i,j,p=1) we move horizontally to (i,j',0).
    // Start: we can choose first move direction, so start with both p=0 and p=1 at distance 0.

    deque<tuple<int,int,int>> dq;
    dist[si][sj][0] = 0;
    dist[si][sj][1] = 0;
    dq.push_back({si, sj, 0});
    dq.push_back({si, sj, 1});

    while (!dq.empty()) {
        auto [i, j, p] = dq.front();
        dq.pop_front();
        int d = dist[i][j][p];
        if (p == 0) {
            // next move must be vertical
            for (int di = -1; di <= 1; di += 2) {
                int ni = i + di;
                if (ni < 0 || ni >= H) continue;
                if (S[ni][j] == '#') continue;
                if (dist[ni][j][1] > d + 1) {
                    dist[ni][j][1] = d + 1;
                    dq.push_back({ni, j, 1});
                }
            }
        } else {
            // next move must be horizontal
            for (int dj = -1; dj <= 1; dj += 2) {
                int nj = j + dj;
                if (nj < 0 || nj >= W) continue;
                if (S[i][nj] == '#') continue;
                if (dist[i][nj][0] > d + 1) {
                    dist[i][nj][0] = d + 1;
                    dq.push_back({i, nj, 0});
                }
            }
        }
    }

    int ans = min(dist[gi][gj][0], dist[gi][gj][1]);
    if (ans >= INF) ans = -1;
    cout << ans << "\n";

    return 0;
}
