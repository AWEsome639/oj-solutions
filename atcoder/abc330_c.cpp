#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC330 C: minimize |x^2 + y^2 - D| for non-negative integers x,y.
// It suffices to try x = 0..floor(sqrt(D))+1:
// - if x^2 >= D, best y is 0 and x^2-D grows with x, so only the smallest
//   such x (<= floor(sqrt(D))+1) matters;
// - if x^2 < D, the best y is floor(sqrt(D-x^2)) or ceil(sqrt(D-x^2)).
// isqrt uses sqrt(long double) then integer corrections, all values <=~2e12
// fit in signed 64-bit.
static ll isqrt(ll x) {
    ll r = (ll)sqrt((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll D;
    if (!(cin >> D)) return 0;
    ll ans = LLONG_MAX;
    ll r = isqrt(D);
    for (ll x = 0; x <= r + 1; ++x) {
        ll x2 = x * x;
        ll rest = D - x2;
        if (rest <= 0) {
            ll diff = x2 - D;
            if (diff < ans) ans = diff;
            continue;
        }
        ll y = isqrt(rest);
        ll d1 = x2 + y * y - D; if (d1 < 0) d1 = -d1;
        ll d2 = x2 + (y + 1) * (y + 1) - D; if (d2 < 0) d2 = -d2;
        if (d1 < ans) ans = d1;
        if (d2 < ans) ans = d2;
    }
    cout << ans << '\n';
    return 0;
}
