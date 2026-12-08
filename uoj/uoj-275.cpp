// UOJ #275 【清华集训2016】组合数问题
// Lucas 定理：C(i,j) 不是 k 的倍数 <=> j 的 k 进制每一位都 <= i 的对应位。
// 数位 DP 统计「不是倍数」的对数，再用总对数减去它。
#include <cstdio>

typedef long long ll;
typedef unsigned long long ull;

static const ll MOD = 1000000007LL;

static int N[80], M[80];   // k 进制数字，下标 0 为最高位，左侧补零
static ll dp[4], ndp[4];   // 状态 = (i 贴紧 n) * 2 + (j 贴紧 m)

// 把 x 写成 dstlen 位的 k 进制（高位补 0），dst[0] 为最高位
static void decomposeInto(ull x, ull k, int *dst, int dstlen) {
    int i = dstlen - 1;
    while (i >= 0) {
        dst[i] = (int)(x % k);
        x /= k;
        --i;
    }
}

int main(void) {
    int t;
    ll k;
    if (scanf("%d %lld", &t, &k) != 2) return 0;
    const ull kk = (ull)k;
    const int kmax = (int)k - 1;
    const ll inv2 = (MOD + 1) / 2;

    while (t-- > 0) {
        ull n, m;
        if (scanf("%llu %llu", &n, &m) != 2) return 0;

        int ln = 1, lm = 1;
        {
            ull a = n, b = m;
            while (a >= kk) { a /= kk; ++ln; }
            while (b >= kk) { b /= kk; ++lm; }
        }
        int len = ln > lm ? ln : lm;
        decomposeInto(n, kk, N, len);
        decomposeInto(m, kk, M, len);

        dp[0] = dp[1] = dp[2] = 0;
        dp[3] = 1;  // 初始：i、j 都还贴紧上界

        for (int p = 0; p < len; ++p) {
            ndp[0] = ndp[1] = ndp[2] = ndp[3] = 0;
            const int dn = N[p], dm = M[p];
            for (int a = 0; a < 2; ++a) {
                const int hiI = a ? dn : kmax;
                for (int b = 0; b < 2; ++b) {
                    const ll cur = dp[a * 2 + b];
                    if (cur == 0) continue;
                    const int hiJ = b ? dm : kmax;
                    for (int ii = 0; ii <= hiI; ++ii) {
                        const int jj = ii < hiJ ? ii : hiJ;  // j_d 的上界
                        const int a2 = (a && ii == dn) ? 1 : 0;
                        if (jj == hiJ) {
                            // j_d == hiJ：b 的贴紧状态保持
                            int s = a2 * 2 + b;
                            ndp[s] = (ndp[s] + cur) % MOD;
                            // j_d in [0, hiJ-1]：j 变松
                            if (jj > 0) {
                                s = a2 * 2;
                                ndp[s] = (ndp[s] + cur * (ll)jj) % MOD;
                            }
                        } else {
                            // j_d in [0, jj] 全部小于 hiJ：j 变松
                            const int s = a2 * 2;
                            ndp[s] = (ndp[s] + cur * (ll)(jj + 1)) % MOD;
                        }
                    }
                }
            }
            for (int s = 0; s < 4; ++s) dp[s] = ndp[s];
        }

        ll good = 0;
        for (int s = 0; s < 4; ++s) { good += dp[s]; good %= MOD; }

        // 总对数 sum_{i=0}^{n} (min(i,m)+1)
        const ull smin = n < m ? n : m;
        ll total = (((smin + 1) % (ull)MOD) * ((smin + 2) % (ull)MOD)) % MOD;
        total = total * inv2 % MOD;
        if (n > m) {
            ll extra = (ll)((n - m) % (ull)MOD) * (ll)((m + 1) % (ull)MOD) % MOD;
            total = (total + extra) % MOD;
        }

        ll ans = (total - good) % MOD;
        if (ans < 0) ans += MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
