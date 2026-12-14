#include <bits/stdc++.h>
using namespace std;

int a[355];
static int dp[41][41][41][41];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    // Count how many cards of each type we own.
    int cnt[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < m; ++i) {
        int b;
        scanf("%d", &b);
        ++cnt[b];
    }

    // dp[c1][c2][c3][c4]: best score after using c1..c4 cards of each type.
    // The cell reached is 1 + c1 + 2*c2 + 3*c3 + 4*c4 (1-based).
    for (int c1 = 0; c1 <= cnt[1]; ++c1) {
        for (int c2 = 0; c2 <= cnt[2]; ++c2) {
            for (int c3 = 0; c3 <= cnt[3]; ++c3) {
                for (int c4 = 0; c4 <= cnt[4]; ++c4) {
                    int pos = 1 + c1 + 2 * c2 + 3 * c3 + 4 * c4;
                    if (c1 + c2 + c3 + c4 == 0) {
                        dp[0][0][0][0] = a[1];  // start cell score is free
                        continue;
                    }
                    int best = -1;
                    if (c1 > 0) best = max(best, dp[c1 - 1][c2][c3][c4]);
                    if (c2 > 0) best = max(best, dp[c1][c2 - 1][c3][c4]);
                    if (c3 > 0) best = max(best, dp[c1][c2][c3 - 1][c4]);
                    if (c4 > 0) best = max(best, dp[c1][c2][c3][c4 - 1]);
                    dp[c1][c2][c3][c4] = best + a[pos];
                }
            }
        }
    }

    printf("%d\n", dp[cnt[1]][cnt[2]][cnt[3]][cnt[4]]);
    return 0;
}
