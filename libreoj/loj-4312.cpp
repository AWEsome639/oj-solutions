#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll isqrt(ll D) {
    if (D < 0) return -1;
    ll lo = 0, hi = 2000000002LL;
    while (lo < hi) {
        ll mid = (lo + hi + 1) / 2;
        if (mid <= D / mid && mid * mid <= D) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll a, b, k, m;
        scanf("%lld %lld %lld %lld", &a, &b, &k, &m);
        ll s = k + 2;
        ll D = s * s - 4 * m;
        if (D < 0) { printf("-1\n"); continue; }
        ll r = isqrt(D);
        if (r * r != D) { printf("-1\n"); continue; }
        if (((s - r) & 1)) { printf("-1\n"); continue; }
        ll x = (s - r) / 2, y = (s + r) / 2;
        if (x < 1 || y < 1) { printf("-1\n"); continue; }
        if (x <= a && y <= b) {
            printf("%lld %lld\n", x - 1, y - 1);
        } else if (y <= a && x <= b) {
            printf("%lld %lld\n", y - 1, x - 1);
        } else {
            printf("-1\n");
        }
    }
    return 0;
}
// Time: O(t log(max k)), Memory: O(1)
