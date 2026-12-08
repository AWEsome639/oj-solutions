// UOJ #685 【CSP-S 2021】括号序列
// 标准 IO：输出方案数 mod 1e9+7，无 SPJ、无 grader。
//
// 记 f[i][j] = s[i..j] 能成为「符合规范的超级括号序列」的方案数
//    g[i][j] = s[i..j] 能成为「( X )」形原子块（首尾括号互相匹配）的方案数
//              X ∈ { 空, S, A, SA, AS }（S 为 1..k 个 * 的非空串，A 为合法序列）
//    h[p][j] = f[p][j] + sum_{t=1..min(k,run[p])} f[p+t][j]
//              = 「[p..j] 为 S B 或 B」的方案数（规则 2 的 AB / ASB 尾巴，t 为前缀 * 长度）
// 规则 2 的拼接按「首个原子块」唯一分解：f[i][j] = g[i][j] + sum_{m} g[i][m]*h[m+1][j]
#include <cstdio>
#include <algorithm>

static const int MAXN = 505;
static const int MOD = 1000000007;

static int n, k;
static char s[MAXN];
static int f[MAXN][MAXN];
static int g[MAXN][MAXN];
static int h[MAXN][MAXN];
static int runR[MAXN];   // runR[i]：从 i 开始连续「可作 '*'」的字符数
static int runL[MAXN];   // runL[i]：以 i 结尾连续「可作 '*'」的字符数

int main() {
    if (scanf("%d %d", &n, &k) != 2) return 0;
    if (scanf("%s", s + 1) != 1) return 0;

    runR[n + 1] = 0;
    for (int i = n; i >= 1; --i)
        runR[i] = (s[i] == '*' || s[i] == '?') ? runR[i + 1] + 1 : 0;
    runL[0] = 0;
    for (int i = 1; i <= n; ++i)
        runL[i] = (s[i] == '*' || s[i] == '?') ? runL[i - 1] + 1 : 0;

    for (int len = 2; len <= n; ++len) {
        for (int i = 1; i + len - 1 <= n; ++i) {
            int j = i + len - 1;
            /* ---------- g[i][j]：形如 (X) 的原子块 ---------- */
            if ((s[i] == '(' || s[i] == '?') && (s[j] == ')' || s[j] == '?')) {
                long long r = 0;
                if (len == 2) {
                    r = 1;                                   // ()
                } else if (len - 2 <= k && runR[i + 1] >= len - 2) {
                    r = 1;                                   // (S)，S 非空且长度 <= k
                }
                r += f[i + 1][j - 1];                        // (A)
                int L = std::min(k, runR[i + 1]);
                if (L > len - 2) L = len - 2;                // 留出非空的 A
                for (int t = 1; t <= L; ++t) r += f[i + t + 1][j - 1];   // (S A)
                int L2 = std::min(k, runL[j - 1]);
                if (L2 > len - 2) L2 = len - 2;
                for (int t = 1; t <= L2; ++t) r += f[i + 1][j - t - 1];  // (A S)
                g[i][j] = (int)(r % MOD);
            }
            /* ---------- f[i][j]：原子块 + 若干 (S)B 尾巴 ---------- */
            long long tot = g[i][j];
            for (int m = i + 1; m <= j - 1; ++m)
                if (g[i][m]) {
                    tot += (long long)g[i][m] * h[m + 1][j] % MOD;   // 逐项取模，防 long long 溢出
                    if (tot >= (long long)MOD * MOD) tot %= MOD;
                }
            f[i][j] = (int)(tot % MOD);
            /* ---------- h[i][j] ---------- */
            long long hv = f[i][j];
            int L3 = std::min(k, runR[i]);
            for (int t = 1; t <= L3 && i + t <= j; ++t) hv += f[i + t][j];
            h[i][j] = (int)(hv % MOD);
        }
    }
    printf("%d\n", f[1][n]);
    return 0;
}
