#include <cstdio>
#include <cstring>
typedef long long ll;
static const ll MOD = 1000000007LL;
static int divmask[10];
static ll dp[1024], nd[1024];
static ll ans[1001];
int main(){
    int d, e, mask;
    memset(divmask, 0, sizeof(divmask));
    for (d = 2; d <= 9; d++)
        for (e = 2; e <= 9; e++)
            if (d % e == 0) divmask[d] |= (1 << e);
    memset(dp, 0, sizeof(dp));
    dp[0] = 1;
    for (d = 2; d <= 9; d++) dp[1 << d] = 1;
    ans[1] = 0;
    for (mask = 0; mask < 1024; mask++) ans[1] = (ans[1] + dp[mask]) % MOD;
    int n;
    for (n = 2; n <= 1000; n++) {
        memset(nd, 0, sizeof(nd));
        for (mask = 0; mask < 1024; mask++) {
            if (dp[mask] == 0) continue;
            nd[mask] = (nd[mask] + dp[mask]) % MOD;
            for (d = 2; d <= 9; d++) {
                if (divmask[d] & mask) {
                    int nm = mask | (1 << d);
                    nd[nm] = (nd[nm] + dp[mask]) % MOD;
                }
            }
        }
        for (mask = 0; mask < 1024; mask++) dp[mask] = nd[mask];
        ans[n] = 0;
        for (mask = 0; mask < 1024; mask++) ans[n] = (ans[n] + dp[mask]) % MOD;
    }
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        scanf("%d", &n);
        if (n < 1) n = 1;
        if (n > 1000) n = 1000;
        printf("%lld\n", ans[n]);
    }
    return 0;
}
