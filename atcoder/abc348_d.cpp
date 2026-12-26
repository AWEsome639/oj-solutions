#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;
    vector<string> A(H);
    for (int i = 0; i < H; i++) cin >> A[i];

    int sr = -1, sc = -1, tr = -1, tc = -1;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (A[i][j] == 'S') { sr = i; sc = j; }
            if (A[i][j] == 'T') { tr = i; tc = j; }
        }
    }

    int N;
    cin >> N;
    // best[i][j] = max energy we can have when arriving at (i,j) and using a medicine there
    // med[i][j] = energy of medicine at (i,j), or -1 if none
    vector<vector<int>> med(H, vector<int>(W, -1));
    for (int k = 0; k < N; k++) {
        int r, c, e;
        cin >> r >> c >> e;
        r--; c--;
        med[r][c] = e;
    }

    // best[i][j] = maximum energy we can have when standing on (i,j) after optionally using medicine
    vector<vector<int>> best(H, vector<int>(W, -1));

    // We can use medicine at start
    if (med[sr][sc] != -1) best[sr][sc] = med[sr][sc];

    // Dijkstra-like: process cells in order of decreasing energy
    // Use a max-heap of (energy, r, c)
    priority_queue<tuple<int,int,int>> pq;
    if (best[sr][sc] != -1) pq.push({best[sr][sc], sr, sc});

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!pq.empty()) {
        auto [e, r, c] = pq.top();
        pq.pop();
        if (e < best[r][c]) continue; // outdated
        if (e == 0) continue; // cannot move further

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
            if (A[nr][nc] == '#') continue;

            int ne = e - 1;
            // if there is a medicine at (nr,nc), we can use it to set energy
            if (med[nr][nc] != -1) {
                ne = max(ne, med[nr][nc]);
            }
            if (ne > best[nr][nc]) {
                best[nr][nc] = ne;
                pq.push({ne, nr, nc});
            }
        }
    }

    if (best[tr][tc] != -1) cout << "Yes\n";
    else cout << "No\n";

    return 0;
}
