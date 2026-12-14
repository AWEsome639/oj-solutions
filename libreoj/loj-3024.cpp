#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll floor_sqrt(ll x) {
    if (x <= 0) return 0;
    ll r = (ll)sqrtl((long double)x);
    while (r > 0 && r * r > x) --r;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}

static ll ceil_sqrt(ll x) {
    if (x <= 0) return 0;
    ll r = floor_sqrt(x);
    if (r * r < x) ++r;
    return r;
}

static ll floor_cbrt(ll x) {
    if (x <= 0) return 0;
    ll lo = 1, hi = 1000001, ans = 1;
    while (lo <= hi) {
        ll mid = (lo + hi) / 2;
        if (mid <= 1000000000LL && mid * mid * mid <= x) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans;
}

static ll ceil_cbrt(ll x) {
    if (x <= 0) return 0;
    ll r = floor_cbrt(x);
    if (r * r * r < x) ++r;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b, k;
    cin >> a >> b >> k;
    ll ylo = ceil_cbrt(a), yhi = floor_cbrt(b);
    ll ans = 0;
    for (ll y = ylo; y <= yhi; ++y) {
        ll v = y * y * y;
        ll lo2 = max(a, v - k);
        ll hi2 = min(b, v + k);
        if (lo2 > hi2) continue;
        ll xl = ceil_sqrt(lo2), xr = floor_sqrt(hi2);
        if (xl <= xr) ans += xr - xl + 1;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(cuberoot(b) log b), Memory: O(1)
