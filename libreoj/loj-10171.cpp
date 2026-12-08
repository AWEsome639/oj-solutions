// LOJ 10171 「一本通 5.4 例 2」牧场的安排 (USACO 2006 Nov Gold Corn Fields)
// M,N <= 12 状压 DP：每行一个掩码，行内不能有相邻 1，且只能放在肥沃格上；
// 相邻两行掩码的与必须为 0。答案对 10^8 取模。
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 100000000LL;   // 题意：除以 10^8 的余数

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    vector<int> fert(m, 0);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int x = 0;
            scanf("%d", &x);
            if (x) fert[i] |= 1 << j;
        }
    }

    const int full = 1 << n;
    vector<int> masks;                       // 行内无相邻 1 的掩码
    for (int s = 0; s < full; s++)
        if (!(s & (s << 1))) masks.push_back(s);

    const int V = (int)masks.size();
    vector<long long> dp(V, 0), ndp(V, 0);
    // dp[v] 表示上一行掩码为 masks[v] 的方案数；第一行之前视为一整行空格(掩码 0)
    dp[0] = 1;                               // masks[0] == 0

    for (int i = 0; i < m; i++) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int v = 0; v < V; v++) {
            int s = masks[v];
            if (s & ~fert[i]) continue;      // 只能在肥沃格种草
            long long sum = 0;
            for (int u = 0; u < V; u++) {
                if (masks[u] & s) continue;  // 上下不能相邻
                sum += dp[u];
            }
            ndp[v] = sum % MOD;
        }
        dp.swap(ndp);
    }

    long long ans = 0;
    for (int v = 0; v < V; v++) ans = (ans + dp[v]) % MOD;
    printf("%lld\n", ans);
    return 0;
}
