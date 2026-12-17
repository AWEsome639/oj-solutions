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

void print128(lll x) {
    if (x == 0) { putchar('0'); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char buf[64];
    int len = 0;
    while (x > 0) { buf[len++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (len > 0) putchar(buf[--len]);
}

int main() {
    ll n, a, b;
    if (scanf("%lld %lld %lld", &n, &a, &b) != 3) return 0;
    ll P0 = n + 1;
    lll ans = -1;
    for (int r = 1; r <= 60; r++) {
        ll s;
        if (r == 1) {
            s = P0;
        } else {
            long double approx = pow((long double)P0, 1.0L / r);
            s = (ll)ceil(approx);
            if (s < 2) s = 2;
            while (s > 2 && powcap(s - 1, r, P0) >= P0) s--;
            while (powcap(s, r, P0) < P0) s++;
        }
        // t = maximum number of stages using factor (s - 1)
        int t = 0;
        {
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
        lll sumq = (lll)(r - t) * (s - 1) + (lll)t * (s - 2);
        lll cost = (lll)r * a + (lll)b * sumq;
        if (ans < 0 || cost < ans) ans = cost;
    }
    print128(ans);
    putchar('\n');
    return 0;
}
// Time: O(60^2 log n), Memory: O(1)
