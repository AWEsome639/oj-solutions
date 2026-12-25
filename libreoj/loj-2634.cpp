#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
int main() {
    ll N, P, V;
    if (scanf("%lld %lld %lld", &N, &P, &V) != 3) return 0;
    if (N == 1) { printf("0\n"); return 0; }
    // mulCap(a,b,cap) = min(cap, a*b), using __int128 to avoid overflow
    auto mulCap = [&](ll a, ll b, ll cap) -> ll {
        __int128 v = (__int128)a * b;
        return v >= cap ? cap : (ll)v;
    };
    auto powCap = [&](ll base, int exp, ll cap) -> ll {
        ll res = 1;
        while (exp > 0) {
            if (exp & 1) { res = mulCap(res, base, cap); if (res >= cap) return cap; }
            exp >>= 1;
            if (exp) base = mulCap(base, base, cap);
        }
        return res;
    };
    // feasible(t): can at least N participants finish within t minutes?
    // Capacity = max product of branching factors m_i >= 2 with
    // sum (P*m_i + V) <= t. For fixed level count d and sum S, product is
    // maximized by balanced parts: q=S/d, r=S%d -> q^(d-r)*(q+1)^r.
    auto feasible = [&](ll t) -> bool {
        // Each level costs at least 2P+V, and with m=2 repeated log2(N)
        // levels give an upper bound <= 50 levels.
        for (int d = 1; (ll)d * (2 * P + V) <= t; d++) {
            ll rem = t - (ll)d * V;
            if (rem < 0) break;
            ll S = rem / P;              // largest achievable sum of m_i
            if (S < 2LL * d) continue;
            ll q = S / d, r = S % d;
            ll a = powCap(q, d - (int)r, N);
            if (a >= N) return true;
            ll b = powCap(q + 1, (int)r, N);
            if (mulCap(a, b, N) >= N) return true;
        }
        return false;
    };
    int e = 0; ll x = 1;
    while (x < N) { x <<= 1; e++; }
    ll lo = 0, hi = (2 * P + V) * e; // d=e levels of branching factor 2
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
