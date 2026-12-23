#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static ll eggsFromHen(ll D, ll T) {
    if (T < D) return 0;
    // k*D + k*(k-1)/2 <= T  <=> k^2 + (2D-1)k - 2T <= 0
    long double a = (long double)(2 * D - 1);
    long double disc = a * a + 8.0L * (long double)T;
    long double sq = sqrtl(disc);
    ll k = (ll)((sq - a) / 2.0L);
    if (k < 0) k = 0;
    auto ok = [&](ll x) -> bool {
        if (x <= 0) return true;
        i128 cost = (i128)x * D + (i128)x * (x - 1) / 2;
        return cost <= (i128)T;
    };
    while (k > 0 && !ok(k)) --k;
    while (ok(k + 1)) ++k;
    return k;
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    while (t--) {
        int n;
        ll K;
        scanf("%d %lld", &n, &K);
        vector<ll> D(n);
        for (int i = 0; i < n; ++i) scanf("%lld", &D[i]);
        auto enough = [&](ll T) -> bool {
            ll total = 0;
            for (int i = 0; i < n; ++i) {
                total += eggsFromHen(D[i], T);
                if (total >= K) return true;
            }
            return total >= K;
        };
        ll lo = 0, hi = 1;
        while (!enough(hi)) hi *= 2;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (enough(mid)) hi = mid;
            else lo = mid + 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
