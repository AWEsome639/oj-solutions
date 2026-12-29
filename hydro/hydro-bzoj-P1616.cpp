#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, T;
    cin >> N >> M >> T;
    vector<string> grid(N);
    for (int i = 0; i < N; ++i) {
        cin >> grid[i];
    }
    int R1, C1, R2, C2;
    cin >> R1 >> C1 >> R2 >> C2;
    --R1; --C1; --R2; --C2;

    vector<vector<long long>> dp(N, vector<long long>(M, 0));
    dp[R1][C1] = 1;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    for (int t = 0; t < T; ++t) {
        vector<vector<long long>> ndp(N, vector<long long>(M, 0));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                if (dp[i][j] == 0) continue;
                for (int d = 0; d < 4; ++d) {
                    int ni = i + dr[d];
                    int nj = j + dc[d];
                    if (ni >= 0 && ni < N && nj >= 0 && nj < M && grid[ni][nj] == '.') {
                        ndp[ni][nj] += dp[i][j];
                    }
                }
            }
        }
        dp.swap(ndp);
    }

    cout << dp[R2][C2] << "\n";
    return 0;
}
