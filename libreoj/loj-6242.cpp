#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Double-double arithmetic (~31-32 decimal digits)
struct DD {
    double hi, lo;
    DD() : hi(0), lo(0) {}
    DD(double h) : hi(h), lo(0) {}
    DD(double h, double l) : hi(h), lo(l) {}
};

static inline DD two_sum(double a, double b) {
    double s = a + b;
    double v = s - a;
    double e = (a - (s - v)) + (b - v);
    return DD(s, e);
}
static inline DD quick_two_sum(double a, double b) {
    double s = a + b;
    double e = b - (s - a);
    return DD(s, e);
}
static inline DD two_prod(double a, double b) {
    double p = a * b;
    double e = std::fma(a, b, -p);
    return DD(p, e);
}
static inline DD operator+(const DD &a, const DD &b) {
    DD s1 = two_sum(a.hi, b.hi);
    DD s2 = two_sum(a.lo, b.lo);
    double e1 = s1.lo + s2.hi;
    s1 = quick_two_sum(s1.hi, e1);
    e1 = s1.lo + s2.lo;
    s1 = quick_two_sum(s1.hi, e1);
    return s1;
}
static inline DD operator-(const DD &a, const DD &b) {
    return a + DD(-b.hi, -b.lo);
}
static inline DD operator*(const DD &a, const DD &b) {
    DD p = two_prod(a.hi, b.hi);
    double e = p.lo + a.hi * b.lo + a.lo * b.hi;
    return quick_two_sum(p.hi, e);
}
static inline DD operator*(const DD &a, double b) {
    DD p = two_prod(a.hi, b);
    p.lo += a.lo * b;
    return quick_two_sum(p.hi, p.lo);
}
static inline DD operator/(const DD &a, const DD &b) {
    double q1 = a.hi / b.hi;
    DD r = a - b * q1;
    double q2 = r.hi / b.hi;
    r = r - b * q2;
    double q3 = r.hi / b.hi;
    DD res = quick_two_sum(q1, q2);
    return res + DD(q3);
}
static inline DD operator/(const DD &a, double b) {
    double q1 = a.hi / b;
    DD r = a - DD(b) * q1;
    double q2 = r.hi / b;
    return quick_two_sum(q1, q2);
}
static inline DD operator-(const DD &a) { return DD(-a.hi, -a.lo); }
static inline bool dd_lt_zero(const DD &a) { return a.hi < 0.0 || (a.hi == 0.0 && a.lo < 0.0); }

static DD dd_from_dec(const char *s) {
    DD x(0.0);
    int frac = 0;
    bool after = false;
    for (; *s; s++) {
        if (*s == '.') { after = true; continue; }
        if (*s < '0' || *s > '9') continue;
        x = x * 10.0 + DD((double)(*s - '0'));
        if (after) frac++;
    }
    DD p(1.0);
    for (int i = 0; i < frac; i++) p = p * 10.0;
    return x / p;
}

// natural log of an exact positive double in [1,2)
static DD ln_m(double m) {
    // compute y = (m-1)/(m+1) in double-double so that no double rounding is lost
    DD md(m);
    DD y = (md - DD(1.0)) / (md + DD(1.0));
    DD y2 = y * y;
    DD sum(0.0);
    DD ypow = y;
    for (int k = 0; k < 60; k++) {
        DD term = ypow / (double)(2 * k + 1);
        sum = sum + term;
        if (fabs(term.hi) < 1e-36 * (fabs(sum.hi) + 1e-300)) break;
        ypow = ypow * y2;
    }
    return sum * 2.0;
}

static DD LN2, LN10, LN2PI;

static DD ln_int(ll n) {
    // n >= 1 exact
    double m = (double)n;
    int e = 0;
    while (m >= 2.0) { m *= 0.5; e++; }
    DD res = ln_m(m);
    if (e) res = res + LN2 * (double)e;
    return res;
}

static DD dd_exp(const DD &z) {
    // z in [0, ln10]
    DD sum(1.0), term(1.0);
    for (int k = 1; k <= 100; k++) {
        term = term * z / (double)k;
        sum = sum + term;
        if (fabs(term.hi) < 1e-37 * sum.hi) break;
    }
    return sum;
}

int main() {
    ll n;
    int k;
    if (scanf("%lld %d", &n, &k) != 2) return 0;
    LN2 = dd_from_dec("0.6931471805599453094172321214581765680755001343602552");
    LN10 = dd_from_dec("2.3025850929940456840179914546843642076011014886287729");
    DD LNPI = dd_from_dec("1.1447298858494001741434273513530587116472948129153116"); // ln(pi)
    LN2PI = LN2 + LNPI;

    DD lnfact(0.0);
    if (n <= 1000) {
        for (ll i = 2; i <= n; i++) lnfact = lnfact + ln_int(i);
    } else {
        DD nn((double)n);
        DD ln_n = ln_int(n);
        DD n3 = nn * nn * nn;
        DD n5 = n3 * nn * nn;
        DD n7 = n5 * nn * nn;
        // Stirling: ln(n!) = n ln n - n + 0.5 ln(2 pi n) + 1/(12n) - 1/(360 n^3) + 1/(1260 n^5) - 1/(1680 n^7)
        lnfact = nn * ln_n - nn + (LN2PI + ln_n) * 0.5
               + DD(1.0) / (nn * 12.0)
               - DD(1.0) / (n3 * 360.0)
               + DD(1.0) / (n5 * 1260.0)
               - DD(1.0) / (n7 * 1680.0);
    }
    DD lg = lnfact / LN10; // log10(n!)

    ll E = 0;
    DD frac;
    if (n <= 1) {
        E = 0; frac = DD(0.0);
    } else {
        E = (ll)lg.hi;
        frac = lg - DD((double)E);
        DD one(1.0);
        while (!dd_lt_zero(frac) && (frac - one).hi >= 0.0) { E++; frac = frac - one; }
        while (dd_lt_zero(frac)) { E--; frac = frac + one; }
    }

    DD mant = dd_exp(frac * LN10); // in [1,10)

    ll pow10k = 1;
    for (int i = 1; i < k; i++) pow10k *= 10;
    DD scaled = mant * DD((double)pow10k);
    // round half up: q = floor(scaled + 0.5)
    DD x = scaled + DD(0.5);
    ll q = (ll)x.hi;
    DD rem = x - DD((double)q);
    while (rem.hi >= 1.0) { q++; rem = rem - DD(1.0); }
    while (dd_lt_zero(rem)) { q--; rem = rem + DD(1.0); }
    ll rounded = q;
    if (rounded >= 10 * pow10k) {
        rounded /= 10;
        E++;
    }
    ll digit = rounded / pow10k;
    ll fracpart = rounded % pow10k;

    printf("%lld", digit);
    if (k > 1) {
        string fs = to_string(fracpart);
        while ((int)fs.size() < k - 1) fs = "0" + fs;
        while (!fs.empty() && fs.back() == '0') fs.pop_back();
        if (!fs.empty()) printf(".%s", fs.c_str());
    }
    printf("e+%lld\n", E);
    return 0;
}
// Precomputed high-precision Stirling formula for log10(n!) (double-double), O(1) time for n>1000.
