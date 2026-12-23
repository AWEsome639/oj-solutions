#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

int main() {
    ll N, K;
    if (!(cin >> N >> K)) return 0;
    if (N <= 1) { cout << 0 << '\n'; return 0; }

    // count(t) = sum_{i=0}^{min(t,K)} C(t,i) * 2^i, capped at N
    auto count = [&](ll t) -> lll {
        ll lim = min(t, K);
        lll term = 1;   // C(t,0) * 2^0
        lll total = 1;
        for (ll i = 1; i <= lim; ++i) {
            // exact division: term * 2 * (t-i+1) / i == C(t,i) * 2^i
            term = term * 2 * (lll)(t - i + 1) / (lll)i;
            total += term;
            if (total >= (lll)N) return (lll)N;
        }
        return total;
    };

    ll lo = 0, hi = (N + 1) / 2;  // at hi: 1 + 2*hi >= N
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (count(mid) >= (lll)N) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
