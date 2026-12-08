#include <cstdio>

// UOJ #506 【JOISC2020】遗迹
// 计数 DP：按柱子编号从 2N 到 1 扫描，状态 j = 已被占据（"标记"）的高度前缀长度。
// 给定初始高度求最终留下哪些柱子：f[0..n] 全未标记，从 2N 到 1 依次处理柱子 i，
// 取最大的未被标记的 j <= h_i；j=0 则该柱最终消失，否则它最终高度为 j 并标记 j。
// 由此把"相同高度两个柱子不可区分"染色后计数，最后除以 2^n 去重。

static const int MOD = 1000000007;
static const int MAXN = 605;

static int C[MAXN][MAXN];   // 组合数
static int G[MAXN];         // G[k] = 用 k 种高度填满 k 个位置（每种至多两次）的方案
static int f[2 * MAXN + 2][MAXN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int m = 2 * n;
    static char isA[2 * MAXN + 2];
    for (int i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        if (x >= 1 && x <= m) isA[x] = 1;
    }

    for (int i = 0; i <= n; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            int t = C[i - 1][j - 1] + C[i - 1][j];
            if (t >= MOD) t -= MOD;
            C[i][j] = t;
        }
    }

    // g[i][j]: 用了 i 种高度、填满 j 个位置（始终 i >= j），每种高度至多两次
    static int g[MAXN][MAXN];
    g[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= i; j++) {
            long long v = g[i - 1][j];
            if (j >= 1) v += (long long)2 * j * g[i - 1][j - 1];
            if (j >= 2) v += (long long)j * (j - 1) * g[i - 1][j - 2];
            g[i][j] = (int)(v % MOD);
        }
    }
    for (int k = 0; k <= n; k++) G[k] = g[k][k];

    f[m + 1][0] = 1;
    int c0 = 0, c1 = 0;  // 已处理部分中"消失"/"留下"的柱子个数
    for (int i = m; i >= 1; i--) {
        if (isA[i]) {
            c1++;
            for (int j = c0; j <= c1 - 1; j++) {
                int v = f[i + 1][j];
                if (!v) continue;
                int t = f[i][j] + v;              // 最终高度 > j+1，取值延后处理
                if (t >= MOD) t -= MOD;
                f[i][j] = t;
                for (int k = 1; k <= c1 - j; k++) {
                    long long add = (long long)v * C[c1 - j - 1][k - 1] % MOD
                                    * G[k - 1] % MOD * (k + 1) % MOD;
                    int nv = f[i][j + k] + (int)add;
                    if (nv >= MOD) nv -= MOD;
                    f[i][j + k] = nv;
                }
            }
        } else {
            c0++;
            for (int j = c0; j <= c1; j++) {
                int v = f[i + 1][j];
                if (!v) continue;
                f[i][j] = (int)((long long)v * (j - c0 + 1) % MOD);
            }
        }
    }

    long long ans = f[1][n];
    long long inv2 = (MOD + 1) / 2;  // 2 的逆元
    for (int i = 0; i < n; i++) ans = ans * inv2 % MOD;
    printf("%lld\n", ans);
    return 0;
}
