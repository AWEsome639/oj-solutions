#include <bits/stdc++.h>
using namespace std;
typedef long long i64;
static const i64 MOD = 998244353;

// count x in [1,N] satisfying exactly one of:
//  (1) x % 3 == 0
//  (2) decimal repr of x contains digit 3
//  (3) decimal repr of x uses exactly three distinct digits
// digit DP with state (tight, started, mask, rem)

int main() {
    string S;
    if (!(cin >> S)) return 0;
    int n = (int)S.size();
    // dp[tight][started][mask][rem]
    // flatten
    int M = 1 << 10;
    vector<i64> cur(2 * 2 * M * 3, 0), nxt;
    // index: ((tight*2 + started)*M + mask)*3 + rem
    cur[(((1 * 2 + 0) * M + 0) * 3) + 0] = 1;
    for (int pos = 0; pos < n; pos++) {
        nxt.assign(2 * 2 * M * 3, 0);
        int lim = S[pos] - '0';
        for (int tight = 0; tight < 2; tight++) {
            for (int st = 0; st < 2; st++) {
                for (int mask = 0; mask < M; mask++) {
                    for (int rem = 0; rem < 3; rem++) {
                        i64 v = cur[(((tight * 2 + st) * M + mask) * 3) + rem];
                        if (!v) continue;
                        int up = tight ? lim : 9;
                        for (int dg = 0; dg <= up; dg++) {
                            int nt = (tight && dg == lim) ? 1 : 0;
                            int nst = st, nmask = mask, nrem;
                            if (!st && dg == 0) {
                                nst = 0;
                                nrem = 0;
                            } else {
                                nst = 1;
                                nmask = mask | (1 << dg);
                                nrem = (rem * 10 + dg) % 3;
                            }
                            i64 &t = nxt[(((nt * 2 + nst) * M + nmask) * 3) + nrem];
                            t += v;
                            if (t >= MOD) t -= MOD;
                        }
                    }
                }
            }
        }
        cur.swap(nxt);
    }
    i64 ans = 0;
    for (int tight = 0; tight < 2; tight++) {
        for (int mask = 0; mask < M; mask++) {
            for (int rem = 0; rem < 3; rem++) {
                i64 v = cur[(((tight * 2 + 1) * M + mask) * 3) + rem];
                if (!v) continue;
                int c = 0;
                if (rem == 0) c++;
                if (mask >> 3 & 1) c++;
                if (__builtin_popcount((unsigned)mask) == 3) c++;
                if (c == 1) {
                    ans += v;
                    if (ans >= MOD) ans -= MOD;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
