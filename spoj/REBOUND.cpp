// REBOUND - The return of the Cake
// Geometry: A(0,z) throws to C(t,0), reflects to B(x,y).
// Angle of incidence (from ground) is alpha with tan(alpha) = z/t.
// Reflected angle from ground is 2*alpha with tan(2*alpha) = y/(x-t).
// => y/(x-t) = 2*(z/t)/(1-(z/t)^2) = 2*z*t/(t^2 - z^2)
// => (y+2z)*t^2 - 2*z*x*t - y*z^2 = 0
// Positive root: t = z*(x + s) / (y + 2z), where s = sqrt(x^2 + y^2 + 2*y*z)
// We need s to be a perfect square, the division exact, and 0 <= t <= x.

#include <bits/stdc++.h>
using namespace std;

static const int IBUFSZ = 1 << 16;
static char ibuf[IBUFSZ];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readLL(long long &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (long long)(c - '0');
        c = gc();
    }
    out = neg ? -v : v;
    return true;
}

// exact integer square root for non negative values (fits in long long)
static inline long long isqrt_ll(long long n) {
    if (n <= 0) return 0;
    long long r = (long long)sqrtl((long double)n);
    if (r < 0) r = 0;
    // guard against tiny rounding issues from floating point
    while (r > 0 && r > n) --r;
    while (r > 0 && r * r > n) --r;
    while ((r + 1) <= 3037000499LL && (r + 1) * (r + 1) <= n) ++r;
    return r;
}

int main() {
    long long T;
    if (!readLL(T)) return 0;

    string out;
    if (T > 0) out.reserve((size_t)T * 14 + 64);

    char tmp[32];

    for (long long i = 0; i < T; ++i) {
        long long x, y, z;
        if (!readLL(x)) break;
        if (!readLL(y)) break;
        if (!readLL(z)) break;

        // D = x^2 + y^2 + 2*y*z  (at most about 4e18, fits in signed 64 bit)
        long long D = x * x + y * y + 2LL * y * z;
        long long s = isqrt_ll(D);

        bool ok = false;
        long long t = 0;

        if (s > 0 && s * s == D) {
            long long num = z * (x + s);      // at most about 3e18
            long long den = y + 2LL * z;      // positive
            if (den != 0 && num % den == 0) {
                t = num / den;
                if (t >= 0 && t <= x) ok = true;
            }
        }

        if (ok) {
            int len = 0;
            if (t == 0) {
                tmp[len++] = '0';
            } else {
                char b[24];
                int m = 0;
                long long v = t;
                while (v > 0) { b[m++] = (char)('0' + (int)(v % 10)); v /= 10; }
                while (m > 0) tmp[len++] = b[--m];
            }
            tmp[len++] = '\n';
            out.append(tmp, (size_t)len);
        } else {
            out += "Not this time.\n";
        }
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
