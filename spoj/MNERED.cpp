#include <bits/stdc++.h>
using namespace std;

// 2D prefix sum for fast rectangle queries
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> grid(N + 2, vector<int>(N + 2, 0));
    for (int i = 0; i < M; ++i) {
        int r, c;
        cin >> r >> c;
        --r; --c; // 0-based
        grid[r][c]++;
    }

    // Build 2D prefix sum of occupancy (count >= 1)
    vector<vector<int>> occ(N + 2, vector<int>(N + 2, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            occ[i][j] = (grid[i][j] > 0 ? 1 : 0);

    vector<vector<int>> psum(N + 2, vector<int>(N + 2, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            psum[i+1][j+1] = occ[i][j] + psum[i][j+1] + psum[i+1][j] - psum[i][j];

    // Find all divisors h of M with h <= N and w = M/h <= N
    vector<pair<int,int>> rects;
    for (int h = 1; h * h <= M; ++h) {
        if (M % h == 0) {
            int w = M / h;
            if (h <= N && w <= N) rects.emplace_back(h, w);
            if (w <= N && h <= N && w != h) rects.emplace_back(w, h);
        }
    }

    int maxK = 0;
    for (auto &p : rects) {
        int h = p.first, w = p.second;
        for (int i = 0; i + h <= N; ++i) {
            for (int j = 0; j + w <= N; ++j) {
                // Rectangle from (i,j) to (i+h-1, j+w-1)
                int x1 = i, y1 = j, x2 = i + h, y2 = j + w;
                int K = psum[x2][y2] - psum[x1][y2] - psum[x2][y1] + psum[x1][y1];
                if (K > maxK) maxK = K;
            }
        }
    }
    cout << (M - maxK) << '\n';
    return 0;
}
