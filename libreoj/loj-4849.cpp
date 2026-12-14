#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 lll;

ll powcap(ll base, int r, ll cap) {
    lll res = 1;
    for (int i = 0; i < r; i++) {
        res *= base;
        if (res >= cap) return cap;
    }
    return (ll)res;
}

int main() {
    ll n, a, b;
    scanf("%lld %lld %lld", &n, &a, &b);
    ll P0 = n + 1;
    ll ans = LLONG_MAX;
    for (int r = 1; r <= 60; r++) {
        ll s = (ll)ceil(pow((long double)P0, 1.0L / r));
        if (s < 2) s = 2;
        while (powcap(s, r, P0) < P0) s++;
        int t = 0;
        if (s > 2) {
            int lo = 0, hi = r;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                lll prod = 1;
                for (int i = 0; i < r; i++) {
                    prod *= (i < mid ? s - 1 : s);
                    if (prod >= P0) break;
                }
                if (prod >= P0) { t = mid; lo = mid + 1; }
                else hi = mid - 1;
            }
        }
        ll sumq = (ll)(r - t) * (s - 1) + (ll)t * (s - 2);
        ll cost = (ll)r * a + b * sumq;
        ans = min(ans, cost);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(60^2 log n), Memory: O(1)
