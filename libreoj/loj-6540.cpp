#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll countOdd(ll x) {
    if (x < 0) return 0;
    int parity = 0;
    ll ans = 0;
    for (int i = 31; i >= 0; i--) {
        if ((x >> i) & 1) {
            int free = i;
            if (free == 0) {
                if (parity) ans++;
            } else {
                ans += 1LL << (free - 1);
            }
            parity ^= 1;
        }
    }
    if (parity) ans++;
    return ans;
}

int main() {
    int n;
    scanf("%d", &n);
    set<pair<ll,ll>> segs;
    ll E = 0, O = 0;
    for (int q = 0; q < n; q++) {
        ll l, r;
        scanf("%lld %lld", &l, &r);
        auto it = segs.lower_bound({l, LLONG_MIN});
        if (it != segs.begin()) {
            auto pr = prev(it);
            if (pr->second >= l) it = pr;
        }
        ll L = l, R = r;
        while (it != segs.end() && it->first <= R) {
            L = min(L, it->first);
            R = max(R, it->second);
            ll odd = countOdd(it->second) - countOdd(it->first - 1);
            ll even = (it->second - it->first + 1) - odd;
            O -= odd; E -= even;
            it = segs.erase(it);
        }
        segs.insert({L, R});
        ll odd = countOdd(R) - countOdd(L - 1);
        ll even = (R - L + 1) - odd;
        O += odd; E += even;
        printf("%lld\n", E * O);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
