#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll N;
        scanf("%lld", &N);
        ll ans = 0;
        for (ll l = 1; l <= N; ) {
            ll q = N / l;
            ll r = N / q;
            ll a = l + r, b = r - l + 1;
            if (a % 2 == 0) a /= 2; else b /= 2;
            ll sum = (a % MOD) * (b % MOD) % MOD;
            ans = (ans + (q % MOD) * sum) % MOD;
            l = r + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
