#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static ll L, K;
static inline ull ceilSqrt(ull x) {
    ull r = (ull)sqrt((double)x);
    while ((__int128)r * r < x) ++r;
    while (r > 0 && (__int128)(r - 1) * (r - 1) >= x) --r;
    return r;
}
static bool can(ll X) {
    ll cur = 1;
    ll cnt = 0;
    while (cur <= L) {
        if (X <= 2 * cur - 1) {
            cnt += L - cur + 1;
            return cnt >= K;
        }
        ull c1 = (ull)(cur - 1);
        ull target = (ull)X + c1 * c1;
        ull e = ceilSqrt(target);
        if (e < (ull)cur) e = (ull)cur;
        if (e > (ull)L) break;
        ++cnt;
        if (cnt >= K) return true;
        cur = (ll)e + 1;
    }
    return cnt >= K;
}
int main() {
    while (scanf("%lld %lld", &L, &K) == 2) {
        ll lo = 0, hi = (ll)((__int128)L * L / K);
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            if (can(mid)) lo = mid; else hi = mid - 1;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
