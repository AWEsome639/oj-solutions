// UOJ #1011 【CSP-S 2025】员工招聘
// 标准题（非交互 / 非 SPJ / 非 output-only），输出一个整数 mod 998244353
// 做法：把「当前被拒绝或放弃的人数」记作高度 d。
//   第 i 天若 s_i=1 且到岗者 c>d  -> 录用，d 不变；
//   第 i 天若 s_i=1 且 c<=d       -> 放弃，d+1；
//   第 i 天若 s_i=0               -> 必经拒，d+1（对 c 无约束）。
// 于是「模式」= 每个 s_i=1 的天选 hire 还是 fail；高度随失败数递增。
// 给定模式：hire 在高度 t 需 c>t；easy-fail 在高度 t 需 c<=t；hard 天自由（最后 *(n-g)!）。
// 按 c 升序扫描计数：状态 (p=已排天数, O=还开着的 hire 订单数)。
//   pool = L[t] - p + H0[p] + O  （L[t]=#{c<=t}，H0[p]=前 p 天里 s=0 的个数）为公式解，可 O(1) 得。
//   复杂度 O(n^3) 时间 / O(n^2) 空间。
#include <cstdio>
#include <cstring>

typedef long long ll;
static const int MOD = 998244353;

int n, m;
char s[512];
int c_[512];
int L[512];   // L[t] = #{i : c_i <= t}
int H0[512];  // H0[p] = #{i <= p : s_i == '0'}
int Pt[512];  // Pt[t] = #{i : c_i == t}

static int dp[2][512][512];  // dp[p][O]
int cur = 0;

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    scanf("%s", s + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &c_[i]);

    for (int i = 1; i <= n; i++) {
        int v = c_[i];
        if (v < 0) v = 0;
        if (v > n) v = n;
        L[v]++;
    }
    for (int t = 1; t <= n; t++) L[t] += L[t - 1];

    H0[0] = 0;
    for (int p = 1; p <= n; p++) H0[p] = H0[p - 1] + (s[p] == '0' ? 1 : 0);

    for (int t = 0; t <= n; t++) Pt[t] = L[t] - (t ? L[t - 1] : 0);

    int g = 0;
    for (int i = 1; i <= n; i++) if (s[i] == '1') g++;

    ll fac = 1;
    for (int i = 1; i <= n - g; i++) fac = fac * i % MOD;

    memset(dp[cur], 0, sizeof(dp[cur]));
    dp[cur][0][0] = 1;
    ll ans = 0;

    for (int t = 0; t <= n; t++) {
        // --- c 升序扫描：本层有 Pt[t] 个人到达（c == t），各自「填一个开着的订单」或「进池」 ---
        for (int rep = 0; rep < Pt[t]; rep++) {
            int (*A)[512] = dp[cur];
            for (int p = 0; p <= n; p++) {
                int *row = A[p];
                for (int O = 0; O < n; O++) {
                    {
                        ll add = (ll)row[O + 1] * (O + 1) % MOD;
                        int v = row[O] + (int)add;
                        if (v >= MOD) v -= MOD;
                        row[O] = v;
                    }
                }
            }
        }

        // --- 高度 t 上的那些天 ---
        int nxt = cur ^ 1;
        memset(dp[nxt], 0, sizeof(dp[nxt]));
        for (int p = 0; p < n; p++) {
            int *src = dp[cur][p];
            for (int O = 0; O <= n; O++) {
                int v = src[O];
                if (!v) continue;
                if (s[p + 1] == '1') {
                    // hire on easy day：开一个订单（等 c>t 的人来填）
                    if (O + 1 <= n) {
                        int w = dp[cur][p + 1][O + 1] + v;
                        if (w >= MOD) w -= MOD;
                        dp[cur][p + 1][O + 1] = w;
                    }
                    // easy fail：从池里取一个 c<=t 的人
                    ll pool = (ll)L[t] - p + H0[p] + O;
                    if (pool > 0) {
                        ll add = (ll)v * (pool % MOD) % MOD;
                        int w = dp[nxt][p + 1][O] + (int)add;
                        if (w >= MOD) w -= MOD;
                        dp[nxt][p + 1][O] = w;
                    }
                } else {
                    // hard day：任何人都会被拒，无约束
                    int w = dp[nxt][p + 1][O] + v;
                    if (w >= MOD) w -= MOD;
                    dp[nxt][p + 1][O] = w;
                }
            }
        }

        // --- 收尾：p==n 即所有天排完，此时失败数 t = f，录用数 = n-t ---
        if (t <= n - m) {
            int A = n - L[t];  // 还有 A 个 c>t 的人可以来填剩下的订单
            for (int O = 0; O <= n; O++) {
                int v = dp[cur][n][O];
                if (!v) continue;
                if (O > A) continue;
                ll f = 1;
                for (int k = 0; k < O; k++) f = f * (A - k) % MOD;
                ans = (ans + (ll)v * f) % MOD;
            }
        }

        cur = nxt;
    }

    ans = ans * fac % MOD;
    printf("%lld\n", ans);
    return 0;
}
