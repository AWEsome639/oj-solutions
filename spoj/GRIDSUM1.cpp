#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static inline ll S1(ll x) { return x * (x + 1) / 2; }
static inline ll S2(ll x) { return x * (x + 1) * (2 * x + 1) / 6; }
static ll countGrid(ll a, ll b, ll n) {
    ll D = b - a;
    ll total = 0;
    for (ll p = a; p <= b; ++p) {
        ll K = n - p - 2 * a - b;
        for (ll M = 0; M <= D; ++M) {
            ll r = min(D, K + D - M);
            // diagonal m == M
            ll L = max(0LL, K - M);
            ll wd = r - L + 1;
            if (wd > 0) total += wd * wd;
            if (M == 0) continue;
            // off-diagonal pairs m < M with weight 2
            ll lo = max(0LL, K), hi = M - 1;
            if (lo <= hi) {
                ll w = r + 1;
                if (w > 0) total += 2LL * (hi - lo + 1) * w * w;
            }
            ll hi2 = min(M - 1, K - 1);
            if (hi2 >= 0) {
                ll C = r - K + 1;
                ll lo2 = max(0LL, 1 - C);
                if (lo2 <= hi2) {
                    ll cnt = hi2 - lo2 + 1;
                    ll sm = S1(hi2) - S1(lo2 - 1);
                    ll sm2 = S2(hi2) - S2(lo2 - 1);
                    total += 2LL * (sm2 + 2 * C * sm + C * C * cnt);
                }
            }
        }
    }
    return total;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int a, b, n;
        scanf("%d %d %d", &a, &b, &n);
        out += to_string(countGrid(a, b, n));
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
