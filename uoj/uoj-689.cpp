// UOJ #689 【NOIP2021】数列
// 统计长度 n、每项 in [0,m] 的序列 a，权值 prod v_{a_i}，
// 满足 popcount(sum 2^{a_i}) <= k 的权值和 mod 998244353.
//
// 做法：设 c_i = 满足 a_j = i 的个数，则 S = sum_i c_i * 2^i。
// 按二进制位从低到高 DP，逐位决定 c_i，状态 (已放置的数的个数 used, 进位 carry, 已累计的 1 的个数 ones)。
// 组合数因子 C(n-used, c) 对应把剩余位置分给 c 个取值为 i 的位置；权值乘 v_i^c。
// DP 完 m 位后，剩余进位 carry 的 popcount 加上 ones 即 S 的 popcount。
#include <cstdio>
#include <cstring>

namespace {
const int MOD = 998244353;
const int MAXN = 35;   // n <= 30
const int MAXM = 105;  // m <= 100

int n, m, k;
int v[MAXM];
int C[MAXN][MAXN];          // 组合数
int mulp[MAXM][MAXN][MAXN]; // mulp[i][used][c] = C(n-used,c) * v_i^c
int dp[2][MAXN][MAXN][MAXN]; // [used][carry][ones]
}  // namespace

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 1;
    for (int i = 0; i <= m; ++i) {
        if (scanf("%d", &v[i]) != 1) return 1;
        v[i] %= MOD;
    }

    for (int i = 0; i <= n; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j) {
            C[i][j] = (int)(((long long)C[i - 1][j - 1] + C[i - 1][j]) % MOD);
        }
        for (int j = i + 1; j <= n; ++j) C[i][j] = 0;
    }
    for (int i = 0; i <= m; ++i) {
        long long p = 1;
        for (int c = 0; c <= n; ++c) {
            for (int used = 0; used + c <= n; ++used) {
                mulp[i][used][c] = (int)((long long)C[n - used][c] * p % MOD);
            }
            p = p * v[i] % MOD;
        }
    }

    int cu = 0, nx = 1;
    memset(dp[cu], 0, sizeof(dp[cu]));
    dp[cu][0][0][0] = 1;
    for (int i = 0; i <= m; ++i) {
        memset(dp[nx], 0, sizeof(dp[nx]));
        for (int used = 0; used <= n; ++used) {
            for (int carry = 0; carry <= n; ++carry) {
                for (int ones = 0; ones <= k; ++ones) {
                    int cur = dp[cu][used][carry][ones];
                    if (!cur) continue;
                    for (int c = 0; used + c <= n; ++c) {
                        int t = carry + c;
                        int nc = t >> 1;
                        int no = ones + (t & 1);
                        if (no > k) continue;
                        int add = (int)((long long)cur * mulp[i][used][c] % MOD);
                        int &d = dp[nx][used + c][nc][no];
                        d += add;
                        if (d >= MOD) d -= MOD;
                    }
                }
            }
        }
        cu ^= 1;
        nx ^= 1;
    }

    long long ans = 0;
    for (int carry = 0; carry <= n; ++carry) {
        int pc = __builtin_popcount(carry);
        for (int ones = 0; ones + pc <= k; ++ones) {
            ans += dp[cu][n][carry][ones];
        }
    }
    printf("%d\n", (int)(ans % MOD));
    return 0;
}
