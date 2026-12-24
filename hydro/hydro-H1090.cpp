#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll n, m, p;
    if (scanf("%lld %lld %lld", &n, &m, &p) != 3) return 0;
    ll x = (n - 1) % p;
    ll w0 = 1 % p, w1 = 0, d0 = 0, d1 = 0;
    for (ll v = m; v >= 1; --v) {
        ll vp = v % p;
        ll nw0 = (x * w0 + w1) % p;
        ll nw1 = (x * w1 + w0) % p;
        ll nd0 = (x * d0 + d1 - vp * w1) % p;
        ll nd1 = (x * d1 + d0 + vp * w0) % p;
        if (nd0 < 0) nd0 += p;
        if (nd1 < 0) nd1 += p;
        w0 = nw0; w1 = nw1; d0 = nd0; d1 = nd1;
    }
    printf("%lld\n", (d0 + d1) % p);
    return 0;
}
