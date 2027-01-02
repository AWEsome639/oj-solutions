#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353LL;
int main() {
    int n, d;
    if (scanf("%d %d", &n, &d) != 2) return 1;
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    int W = 2 * d + 1;
    int SZ = 1 << W;
    vector<long long> dp(SZ, 0), ndp(SZ, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        fill(ndp.begin(), ndp.end(), 0);
        int lo = i - d;
        int vlo = max(1, lo), vhi = min(n, i + d);
        for (int mask = 0; mask < SZ; mask++) {
            long long cur = dp[mask];
            if (!cur) continue;
            for (int v = vlo; v <= vhi; v++) {
                if (a[i - 1] != -1 && v != a[i - 1]) continue;
                int b = v - lo;
                if ((mask >> b) & 1) continue;
                int nm = mask | (1 << b);
                if (lo >= 1 && !((nm >> 0) & 1)) continue;
                int sh = nm >> 1;
                ndp[sh] += cur;
                if (ndp[sh] >= MOD) ndp[sh] -= MOD;
            }
        }
        dp.swap(ndp);
    }
    // 收尾：值 ≤ n 的位必须已用，> n 的位必须未用
    long long ans = 0;
    int base = n + 1 - d;
    for (int mask = 0; mask < SZ; mask++) {
        if (!dp[mask]) continue;
        bool ok = true;
        for (int j = 0; j < W; j++) {
            int v = base + j;
            int b = (mask >> j) & 1;
            if (v >= 1 && v <= n) { if (!b) ok = false; }
            else { if (b) ok = false; }
        }
        if (ok) { ans += dp[mask]; if (ans >= MOD) ans -= MOD; }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
