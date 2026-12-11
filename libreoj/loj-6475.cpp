#include <cstdio>
#include <algorithm>
#include <climits>
using namespace std;

long long cost[256][256];
long long dp[257][257];
int lev[256], pixels[256];

int main() {
    int d, k;
    if (scanf("%d %d", &d, &k) != 2) return 0;
    for (int i = 0; i < d; ++i) scanf("%d %d", &lev[i], &pixels[i]);

    for (int l = 0; l < d; ++l) {
        long long best = -1;
        for (int r = l; r < d; ++r) {
            best = -1;
            for (int c = 0; c <= 255; ++c) {
                long long s = 0;
                for (int t = l; t <= r; ++t) {
                    long long diff = lev[t] - c;
                    s += diff * diff * pixels[t];
                }
                if (best < 0 || s < best) best = s;
            }
            cost[l][r] = best;
        }
    }

    for (int j = 0; j <= k; ++j)
        for (int i = 0; i <= d; ++i) dp[j][i] = LLONG_MAX / 4;
    dp[0][0] = 0;
    for (int j = 1; j <= k; ++j)
        for (int i = 1; i <= d; ++i)
            for (int t = 0; t < i; ++t) {
                if (dp[j - 1][t] >= LLONG_MAX / 4) continue;
                long long cand = dp[j - 1][t] + cost[t][i - 1];
                if (cand < dp[j][i]) dp[j][i] = cand;
            }

    long long ans = LLONG_MAX;
    for (int j = 1; j <= k && j <= d; ++j) ans = min(ans, dp[j][d]);
    printf("%lld\n", ans);
    return 0;
}
