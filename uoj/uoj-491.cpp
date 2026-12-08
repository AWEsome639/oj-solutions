// UOJ #491 【CSP-S 2019】Emiya 家今天的饭
// 传统 IO，非交互，无 SPJ。
// 题意：n 种烹饪方法，m 种食材，a[i][j] 种菜；选 k>=1 道菜，
//       烹饪方法互异，且每种食材出现次数 <= floor(k/2)。
// 做法：容斥。总方案 = prod_i (1 + s_i) - 1，s_i = sum_j a[i][j]。
//       不合法的方案里，恰有一种食材出现次数 > k/2（不可能有两种同时过半）。
//       枚举该食材 j，做 "cnt_j - cnt_其它" 的 DP，最后取 d>0 的部分减掉。
// 复杂度 O(n^2 m) = 100*200*2000 ≈ 2e7，空间 O(nm)。
#include <cstdio>
#include <cstring>

static const int MOD = 998244353;

static int a[105][2005];
static int s[105];
static const int OFF = 105;
static long long cur[215], nxt[215];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        long long sum = 0;
        for (int j = 0; j < m; ++j) {
            scanf("%d", &a[i][j]);
            sum += a[i][j];
        }
        s[i] = (int)(sum % MOD);
    }

    // 总方案数（含空集）
    long long total = 1;
    for (int i = 0; i < n; ++i) total = total * (s[i] + 1) % MOD;
    total = (total - 1 + MOD) % MOD;  // 去掉空集

    long long bad = 0;
    for (int j = 0; j < m; ++j) {
        memset(cur, 0, sizeof(cur));
        cur[OFF] = 1;  // 偏移 OFF，d = cnt_j - cnt_other
        for (int i = 0; i < n; ++i) {
            int aij = a[i][j];
            int oth = (int)((s[i] - aij) % MOD);
            if (oth < 0) oth += MOD;
            int lo = OFF - i - 1, hi = OFF + i + 1;
            memset(nxt, 0, sizeof(nxt));
            for (int d = lo; d <= hi; ++d) {
                long long v = cur[d] + (long long)aij * cur[d - 1] +
                              (long long)oth * cur[d + 1];
                nxt[d] = v % MOD;
            }
            memcpy(cur, nxt, sizeof(cur));
        }
        for (int d = OFF + 1; d <= OFF + n; ++d) bad += cur[d];
        bad %= MOD;
    }

    long long ans = (total - bad) % MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
