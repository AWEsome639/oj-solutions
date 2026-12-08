// LibreOJ #10152 「一本通 5.1 练习 3」矩阵取数游戏 (NOIP 2007)
// 区间 DP + __int128
// 每行独立：dp[l][r] = 取完区间 [l,r] 的最大得分。
// 区间长度 len 时已取走 m-len 个，本次是第 (m-len+1) 次取数，乘子 2^(m-len+1)。
// dp[l][r] = max(dp[l+1][r] + a[l]*2^(m-len+1), dp[l][r-1] + a[r]*2^(m-len+1))
// 复杂度 O(n*m^2)。
#include <cstdio>

typedef __int128 i128;

static const int MAXM = 82;

static int a[MAXM];
static i128 dp[MAXM][MAXM];
static i128 pow2[MAXM + 1];

static void printInt128(i128 x) {
    if (x == 0) {
        putchar('0');
        putchar('\n');
        return;
    }
    char buf[64];
    int len = 0;
    while (x > 0) {
        buf[len++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    for (int i = len - 1; i >= 0; --i) putchar(buf[i]);
    putchar('\n');
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    pow2[0] = 1;
    for (int i = 1; i <= m; ++i) pow2[i] = pow2[i - 1] * 2;

    i128 total = 0;
    for (int row = 0; row < n; ++row) {
        for (int j = 0; j < m; ++j) {
            if (scanf("%d", &a[j]) != 1) return 0;
        }

        for (int i = 0; i < m; ++i) dp[i][i] = (i128)a[i] * pow2[m];

        for (int len = 2; len <= m; ++len) {
            int e = m - len + 1;
            for (int l = 0; l + len - 1 < m; ++l) {
                int r = l + len - 1;
                i128 takeLeft = dp[l + 1][r] + (i128)a[l] * pow2[e];
                i128 takeRight = dp[l][r - 1] + (i128)a[r] * pow2[e];
                dp[l][r] = takeLeft > takeRight ? takeLeft : takeRight;
            }
        }

        total += dp[0][m - 1];
    }

    printInt128(total);
    return 0;
}
