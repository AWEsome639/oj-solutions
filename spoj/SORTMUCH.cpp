#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;

static const ld LN3 = logl(3.0L);

static inline ld fval(ld n) { return n * logl(n); }

int main() {
    // fast input
    static char buf[1 << 22];
    size_t sz = fread(buf, 1, sizeof(buf), stdin);
    size_t pos = 0;
    auto readLL = [&](ll &out) -> bool {
        while (pos < sz && (buf[pos] < '0' || buf[pos] > '9')) ++pos;
        if (pos >= sz) return false;
        ll v = 0;
        while (pos < sz && buf[pos] >= '0' && buf[pos] <= '9') { v = v * 10 + (buf[pos] - '0'); ++pos; }
        out = v; return true;
    };

    ll t;
    if (!readLL(t)) return 0;
    string outstr;
    outstr.reserve((size_t)t * 11);

    const double ln3d = log(3.0);

    for (ll i = 0; i < t; ++i) {
        ll T; readLL(T);
        double lim = (double)T * ln3d;

        // integer binary search on n in [1, T] using double criterion
        ll lo = 1, hi = T;
        // f(1)=0 always ok
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            double val = (double)mid * log((double)mid);
            if (val <= lim) lo = mid; else hi = mid - 1;
        }
        ll n = lo;

        // refine with long double, tolerance relative
        ld liml = (ld)T * LN3;
        ld tol = 1e-15L * (liml > 1.0L ? liml : 1.0L);
        // step up while next still fits
        int guard = 0;
        while (fval((ld)(n + 1)) <= liml + tol && guard++ < 8) ++n;
        // step down while current does not fit
        guard = 0;
        while (n > 1 && fval((ld)n) > liml + tol && guard++ < 8) --n;

        char tmp[24];
        int len = snprintf(tmp, sizeof(tmp), "%lld\n", n);
        outstr.append(tmp, len);
    }
    fwrite(outstr.data(), 1, outstr.size(), stdout);
    return 0;
}
