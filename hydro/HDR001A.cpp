#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353LL;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    int k;
    scanf("%d", &k);
    sort(a.begin(), a.end());
    vector<ll> dp(k + 1, 0);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        int lim = min(k, i + 1);
        for (int j = lim; j >= 1; j--) {
            ll choices = a[i] - (j - 1);
            if (choices < 0) choices = 0;
            dp[j] = (dp[j] + dp[j - 1] * (choices % MOD)) % MOD;
        }
    }
    printf("%lld\n", dp[k] % MOD);
    return 0;
}
