#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, game = 1;
    while (cin >> n && n != 0) {
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        // dp[i][j] = best score difference for the first player
        // on the even-length interval [i, j].
        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int len = 2; len <= n; len += 2) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                int best = INT_MIN;

                // First player takes the left end.
                if (a[i + 1] >= a[j]) {
                    int rest = (i + 2 <= j) ? dp[i + 2][j] : 0;
                    best = max(best, a[i] - a[i + 1] + rest);
                } else {
                    int rest = (i + 1 <= j - 1) ? dp[i + 1][j - 1] : 0;
                    best = max(best, a[i] - a[j] + rest);
                }

                // First player takes the right end.
                if (a[i] >= a[j - 1]) {
                    int rest = (i + 1 <= j - 1) ? dp[i + 1][j - 1] : 0;
                    best = max(best, a[j] - a[i] + rest);
                } else {
                    int rest = (i <= j - 2) ? dp[i][j - 2] : 0;
                    best = max(best, a[j] - a[j - 1] + rest);
                }

                dp[i][j] = best;
            }
        }

        cout << "In game " << game
             << ", the greedy strategy might lose by as many as "
             << dp[0][n - 1] << " points.\n";
        ++game;
    }

    return 0;
}
