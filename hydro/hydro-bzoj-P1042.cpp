#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 4 coin types, n queries: count ways to pay s with bounds d1..d4.
// Precompute f[j] = unlimited-coin ways for each type, then inclusion-exclusion on 16 subsets.
struct Query { int d[4]; int s; };

int main() {
    int c[4], n;
    if (scanf("%d%d%d%d%d", &c[0], &c[1], &c[2], &c[3], &n) != 5) return 0;
    vector<Query> qs(n);
    int maxS = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d%d%d%d%d", &qs[i].d[0], &qs[i].d[1], &qs[i].d[2], &qs[i].d[3], &qs[i].s);
        if (qs[i].s > maxS) maxS = qs[i].s;
    }
    vector<ll> f(maxS + 1, 0);
    f[0] = 1;
    for (int i = 0; i < 4; ++i) {
        for (int j = c[i]; j <= maxS; ++j) f[j] += f[j - c[i]];
    }
    for (int qi = 0; qi < n; ++qi) {
        int s = qs[qi].s;
        ll ans = 0;
        for (int mask = 0; mask < 16; ++mask) {
            ll rem = s;
            int bits = 0;
            for (int i = 0; i < 4; ++i) {
                if (mask >> i & 1) {
                    rem -= (ll)c[i] * ((ll)qs[qi].d[i] + 1);
                    bits++;
                }
            }
            if (rem < 0) continue;
            if (bits & 1) ans -= f[rem]; else ans += f[rem];
        }
        printf("%lld\n", ans);
    }
    return 0;
}
