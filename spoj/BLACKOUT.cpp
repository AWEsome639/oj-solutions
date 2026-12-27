#include <bits/stdc++.h>
using namespace std;

// 2D prefix sum, 0/1 knapsack

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, Q, K;
    cin >> N >> M >> Q >> K;

    vector<vector<int>> grid(N + 1, vector<int>(M + 1, 0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j)
            cin >> grid[i][j];

    // Build 2D prefix sum
    vector<vector<long long>> psum(N + 1, vector<long long>(M + 1, 0));
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j)
            psum[i][j] = grid[i][j] + psum[i-1][j] + psum[i][j-1] - psum[i-1][j-1];

    // Store (cost, area) for each query
    vector<pair<long long, long long>> items;
    for (int q = 0; q < Q; ++q) {
        int i1, j1, i2, j2;
        cin >> i1 >> j1 >> i2 >> j2;
        long long cost = psum[i2][j2] - psum[i1-1][j2] - psum[i2][j1-1] + psum[i1-1][j1-1];
        long long area = 1LL * (i2 - i1 + 1) * (j2 - j1 + 1);
        if (cost <= K) // Only consider items that can possibly fit
            items.emplace_back(cost, area);
    }

    // 0/1 knapsack
    vector<long long> dp(K + 1, 0);
    for (auto &item : items) {
        long long cost = item.first;
        long long area = item.second;
        for (int w = K; w >= cost; --w) {
            if (dp[w - cost] + area > dp[w])
                dp[w] = dp[w - cost] + area;
        }
    }

    cout << dp[K] << '\n';
    return 0;
}
