#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll mygcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n; ll k;
        scanf("%d %lld", &n, &k);
        ll g = 0;
        for (int i = 0; i < n; ++i) { ll x; scanf("%lld", &x); g = mygcd(g, x); }
        ll ans = 0;
        ll x = g;
        for (ll p = 2; p * p <= x; ++p) {
            if (x % p == 0) {
                ans = max(ans, (k / p) * p);
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) ans = max(ans, (k / x) * x);
        printf("%lld\n", ans);
    }
    return 0;
}
