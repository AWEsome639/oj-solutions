#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n), b(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &a[i], &b[i]);
    // orientation 0: base=a (short), height=b (long); orientation 1: base=b, height=a
    ll dp[2];
    dp[0] = a[0];
    dp[1] = b[0];
    ll prevA = a[0], prevB = b[0];
    for (int i = 1; i < n; ++i) {
        ll w[2] = {a[i], b[i]};
        ll h[2] = {b[i], a[i]};
        ll ph[2] = {prevB, prevA};
        ll ndp[2];
        for (int o = 0; o < 2; ++o) {
            ll best = LLONG_MIN;
            for (int p = 0; p < 2; ++p) {
                ll v = dp[p] + w[o] + llabs(h[o] - ph[p]);
                if (v > best) best = v;
            }
            ndp[o] = best;
        }
        dp[0] = ndp[0]; dp[1] = ndp[1];
        prevA = a[i]; prevB = b[i];
    }
    printf("%lld\n", max(dp[0], dp[1]));
    return 0;
}
