#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static inline long double log10Fact(ll n) {
    if (n <= 1) return 0.0L;
    return lgammal((long double)n + 1.0L) / logl(10.0L);
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    string out;
    out.reserve(t * 12);
    while (t--) {
        ll x;
        scanf("%lld", &x);
        ll lo = 0, hi = 1000000000LL;
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            if (log10Fact(mid) < (long double)x) lo = mid;
            else hi = mid - 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
