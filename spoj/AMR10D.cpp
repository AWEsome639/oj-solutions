#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int d[10] = {0};
        int n = 0;
        int total = 0;

        for (int v = 1; v <= 9; ++v) {
            cin >> d[v];
            n += d[v];
            total += d[v] * v;
        }

        // dp[a][r]: possible to put a digits in odd positions
        // with their digit sum equal to r modulo 11.
        static bool dp[105][11];
        memset(dp, 0, sizeof(dp));
        dp[0][0] = true;

        int processed = 0;

        for (int v = 1; v <= 9; ++v) {
            if (d[v] == 0) continue;

            static bool ndp[105][11];
            memset(ndp, 0, sizeof(ndp));

            for (int a = 0; a <= processed; ++a) {
                for (int r = 0; r < 11; ++r) {
                    if (!dp[a][r]) continue;

                    for (int k = 0; k <= d[v]; ++k) {
                        int na = a + k;
                        int nr = (r + k * v) % 11;
                        ndp[na][nr] = true;
                    }
                }
            }

            processed += d[v];
            memcpy(dp, ndp, sizeof(dp));
        }

        // Divisible by 11 iff odd-position sum == total_sum / 2 (mod 11).
        // Since 2 * 6 == 1 (mod 11), multiply by 6.
        int target = (total % 11) * 6 % 11;

        int answer = -1;

        for (int len = n; len <= 2 * n; ++len) {
            int evenPositions = len / 2;
            int oddPositions = len - evenPositions;

            int low = max(0, n - evenPositions);
            int high = min(n, oddPositions);

            bool possible = false;

            for (int a = low; a <= high; ++a) {
                if (dp[a][target]) {
                    possible = true;
                    break;
                }
            }

            if (possible) {
                answer = len;
                break;
            }
        }

        cout << answer << '\n';
    }

    return 0;
}
