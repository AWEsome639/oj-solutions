#include <cstdio>
#include <algorithm>

// LOJ-3007 「NOIP2018 普及组」摆渡车
// 按到达时刻排序。dp[i][k] = 前 i 人全部送走、最后一班车在时刻 D = a[i]+k 出发的最小等待总和。
// 关键性质：最优方案里 D - a[i] < m（若 ≥ m，则 D = 上一班 + m ≥ a[i]+m，说明第 i 人本可上上一班），
// 所以 k 只需在 [0, 2m] 内取（留余量），状态数 n*(2m+1) ≤ 500*201。
// 转移：从 (j,k)（上一班 D0 = a[j]+k）出发，下一班的出发时刻只有两种候选：
//   A) 恰好在某人的到达时刻 a[i]（i>j），要求 a[i] ≥ D0+m；
//   B) D = D0+m（容量无限，此时恰好接走所有 a ≤ D 的人）。
// 一趟（接走 j+1..i）的等待代价 = (i-j)*D - (S[i]-S[j])。

typedef long long ll;

static const ll INF = (ll)4e18;

static ll a[505], S[505];
static ll dp[505][205];

int main(){
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    std::sort(a + 1, a + 1 + n);
    S[0] = 0;
    for (int i = 1; i <= n; i++) S[i] = S[i - 1] + a[i];
    int K = 2 * m + 1;
    for (int i = 0; i <= n; i++)
        for (int k = 0; k < K; k++) dp[i][k] = INF;
    // 第一班：直接在 a[i] 出发，接走 1..i
    for (int i = 1; i <= n; i++) {
        ll cost = (ll)i * a[i] - S[i];
        if (cost < dp[i][0]) dp[i][0] = cost;
    }
    for (int j = 1; j <= n; j++) {
        for (int k = 0; k < K; k++) {
            if (dp[j][k] >= INF) continue;
            ll base = dp[j][k];
            ll D0 = a[j] + k;
            ll need = D0 + m;
            // A) 下一班在某人的到达时刻出发
            for (int i = j + 1; i <= n; i++) {
                if (a[i] < need) continue;
                ll cost = base + (ll)(i - j) * a[i] - (S[i] - S[j]);
                if (cost < dp[i][0]) dp[i][0] = cost;
            }
            // B) 下一班在 D0+m 出发（接走所有到达 ≤ D0+m 的人）
            int i = (int)(std::upper_bound(a + 1, a + 1 + n, need) - a) - 1;
            if (i > j) {
                int kk = (int)(need - a[i]);
                if (kk >= 0 && kk < K) {
                    ll cost = base + (ll)(i - j) * need - (S[i] - S[j]);
                    if (cost < dp[i][kk]) dp[i][kk] = cost;
                }
            }
        }
    }
    ll ans = INF;
    for (int k = 0; k < K; k++) ans = std::min(ans, dp[n][k]);
    printf("%lld\n", ans);
    return 0;
}
