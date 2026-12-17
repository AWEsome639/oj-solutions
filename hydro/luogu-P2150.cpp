#include <bits/stdc++.h>
using namespace std;

/* P2150 sushi dinner
 * Count ordered pairs (A,B) of subsets of {2..n} with gcd(x,y)=1
 * for every x in A, y in B. Numbers 2..n each go to A, B or neither.
 * Small primes (<=19) are tracked by an 8-bit mask; numbers sharing a
 * prime > 19 form a group that must fall entirely on one side.
 */

static const int MAXM = 1 << 8;

static long long dp[MAXM][MAXM];
static long long f1[MAXM][MAXM];
static long long f2[MAXM][MAXM];

int main() {
    int n;
    long long p;
    if (scanf("%d %lld", &n, &p) != 2) return 0;

    const int sp[8] = {2, 3, 5, 7, 11, 13, 17, 19};

    /* singles: numbers whose remaining factor is 1 (all primes <= 19).
     * grp[q]: numbers whose remaining factor is the prime q > 19. */
    vector<int> singles;
    vector<vector<int> > grp(n + 1, vector<int>());

    for (int i = 2; i <= n; ++i) {
        int x = i;
        int mask = 0;
        for (int j = 0; j < 8; ++j) {
            if (x % sp[j] == 0) {
                mask |= (1 << j);
                while (x % sp[j] == 0) x /= sp[j];
            }
        }
        if (x == 1) {
            singles.push_back(mask);
        } else {
            /* x is a prime greater than 19 (x*x > 500 >= n) */
            grp[x].push_back(mask);
        }
    }

    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1 % p;

    /* Numbers without a large prime factor are independent items. */
    for (size_t k = 0; k < singles.size(); ++k) {
        int s = singles[k];
        memcpy(f1, dp, sizeof(dp));
        memcpy(f2, dp, sizeof(dp));
        for (int m1 = 0; m1 < MAXM; ++m1) {
            for (int m2 = 0; m2 < MAXM; ++m2) {
                long long v = dp[m1][m2];
                if (!v) continue;
                if (!(m2 & s)) {
                    long long &t = f1[m1 | s][m2];
                    t += v;
                    if (t >= p) t -= p;
                }
                if (!(m1 & s)) {
                    long long &t = f2[m1][m2 | s];
                    t += v;
                    if (t >= p) t -= p;
                }
            }
        }
        for (int m1 = 0; m1 < MAXM; ++m1) {
            for (int m2 = 0; m2 < MAXM; ++m2) {
                long long v = f1[m1][m2] + f2[m1][m2] - dp[m1][m2];
                v %= p;
                if (v < 0) v += p;
                dp[m1][m2] = v;
            }
        }
    }

    /* Each large prime forms one group that may only be used by one side. */
    for (int pr = 20; pr <= n; ++pr) {
        if (grp[pr].empty()) continue;
        memcpy(f1, dp, sizeof(dp));
        memcpy(f2, dp, sizeof(dp));
        for (size_t k = 0; k < grp[pr].size(); ++k) {
            int s = grp[pr][k];
            /* whole group to A (or unused): raise m1 */
            for (int m1 = MAXM - 1; m1 >= 0; --m1) {
                for (int m2 = 0; m2 < MAXM; ++m2) {
                    long long v = f1[m1][m2];
                    if (!v || (m2 & s)) continue;
                    long long &t = f1[m1 | s][m2];
                    t += v;
                    if (t >= p) t -= p;
                }
            }
            /* whole group to B (or unused): raise m2 */
            for (int m1 = 0; m1 < MAXM; ++m1) {
                for (int m2 = MAXM - 1; m2 >= 0; --m2) {
                    long long v = f2[m1][m2];
                    if (!v || (m1 & s)) continue;
                    long long &t = f2[m1][m2 | s];
                    t += v;
                    if (t >= p) t -= p;
                }
            }
        }
        for (int m1 = 0; m1 < MAXM; ++m1) {
            for (int m2 = 0; m2 < MAXM; ++m2) {
                long long v = f1[m1][m2] + f2[m1][m2] - dp[m1][m2];
                v %= p;
                if (v < 0) v += p;
                dp[m1][m2] = v;
            }
        }
    }

    long long ans = 0;
    for (int m1 = 0; m1 < MAXM; ++m1) {
        for (int m2 = 0; m2 < MAXM; ++m2) {
            ans += dp[m1][m2];
            if (ans >= p) ans -= p;
        }
    }
    printf("%lld\n", ans % p);
    return 0;
}
