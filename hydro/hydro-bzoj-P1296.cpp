#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, t;
    cin >> n >> m >> t;

    vector<string> board(n);
    for (int i = 0; i < n; ++i) {
        cin >> board[i];
    }

    // rowBest[i][k] = max correct cells in row i using exactly k strokes (k <= m)
    vector<vector<int>> rowBest(n, vector<int>(m + 1, 0));

    for (int i = 0; i < n; ++i) {
        const string &s = board[i];
        // prefix counts of '1'
        vector<int> pref1(m + 1, 0);
        for (int j = 0; j < m; ++j) {
            pref1[j + 1] = pref1[j] + (s[j] == '1');
        }

        // dp[k][j] = max correct cells in first j cells using k strokes
        vector<vector<int>> dp(m + 1, vector<int>(m + 1, -1));
        dp[0][0] = 0;

        for (int k = 1; k <= m; ++k) {
            for (int j = 1; j <= m; ++j) {
                // try last segment [l, j-1] (0-indexed)
                for (int l = 0; l < j; ++l) {
                    if (dp[k - 1][l] < 0) continue;
                    int ones = pref1[j] - pref1[l];
                    int len = j - l;
                    // paint all 0: correct = len - ones
                    int val0 = dp[k - 1][l] + (len - ones);
                    // paint all 1: correct = ones
                    int val1 = dp[k - 1][l] + ones;
                    dp[k][j] = max(dp[k][j], max(val0, val1));
                }
            }
        }

        for (int k = 1; k <= m; ++k) {
            rowBest[i][k] = dp[k][m];
        }
        // rowBest[i][0] = 0 already
    }

    // group knapsack: f[total strokes] = max sum
    vector<int> f(t + 1, 0);
    for (int i = 0; i < n; ++i) {
        vector<int> nf = f;
        for (int used = 0; used <= t; ++used) {
            if (f[used] < 0) continue;
            for (int k = 0; k <= m && used + k <= t; ++k) {
                nf[used + k] = max(nf[used + k], f[used] + rowBest[i][k]);
            }
        }
        f = move(nf);
    }

    int ans = 0;
    for (int used = 0; used <= t; ++used) {
        ans = max(ans, f[used]);
    }
    cout << ans << '\n';

    return 0;
}
