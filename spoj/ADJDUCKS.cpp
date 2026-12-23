#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (ll)4e18;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    sort(a.begin(), a.end());
    vector<ll> dp(n + 1, INF);
    dp[0] = 0;
    if (n >= 1) dp[1] = INF;
    for (int i = 2; i <= n; ++i) {
        ll best = INF;
        if (dp[i - 2] < INF) best = min(best, dp[i - 2] + (a[i - 1] - a[i - 2]));
        if (i >= 3 && dp[i - 3] < INF) best = min(best, dp[i - 3] + (a[i - 1] - a[i - 3]));
        dp[i] = best;
    }
    printf("%lld\n", dp[n]);
    return 0;
}
