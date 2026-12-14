// hydro-6335   luogu#P2293 [HNOI2004] high precision m-th root
// Input: m (1..50) then n (0 <= n <= 10^10000, decimal, up to 10001 digits).
// Output: floor(n^(1/m)) exactly.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Base B = 10^9, one "group" = 9 decimal digits.  Left-pad n with zero groups
// so that its group count is a multiple of m, and let P_j be the integer formed
// by the first j*m groups.
//
// Claim: with x_j = floor(P_j^(1/m)), x_{j+1} = B*x_j + d where
//        d = max{ d in [0,B) : (B*x_j + d)^m <= P_{j+1} }.
// Proof (the greedy step is exact): P_{j+1} = P_j*B^m + tail, tail < B^m.
//   * (B*x_j)^m = B^m*x_j^m <= B^m*P_j <= P_{j+1}  -> d = 0 is feasible;
//   * P_{j+1} < B^m*(x_j+1)^m = (B*x_j + B)^m      -> d = B is infeasible;
//   * (B*x_j + d)^m is strictly increasing in d, so the feasible set is a
//     prefix interval and the largest feasible d gives x_{j+1}.        []
// Base case x_0 = 0, P_0 = 0.  All of this is iterative.
//
// Picking d cheaply.  Put A = B*x_j, t = P_{j+1} - A^m (trial dividend) and
//   inc(d) = (A+d)^m - A^m   (convex, inc(0) = 0, inc'(0) = m*A^(m-1)).
// We need the largest d with inc(d) <= t.  Linearising,
//   d ~= t / (m*A^(m-1))                                        (*)
// with relative error O(d/A).  For j >= 4 we have A >= 10^27 and d < 10^9, so
// d/A <= 10^-18 and (*) is accurate to ~1e-15 relative; the quotient is
// evaluated from the three leading limbs of t and A in long double.
// (Three limbs matter: with only two, the forgotten tail of A can be as large
// as 1e-9 of A, which (*) amplifies by (m-1)<=49 into ~50 units of error in d.)
// The candidate is then repaired with exact big-integer comparisons, and if the
// repair budget is ever exhausted a binary search over the whole digit range
// takes over, so the answer is never guessed.
// For j <= 3 (*) is too coarse and a plain binary search is used (tiny numbers).
//
// Cost: the answer has R = ceil(G/m) groups (G = groups of n); one exact power
// per group, i.e. O(R * log2(m) * (R/2)^2) limb products, ~4e7 for the worst
// case n = 10^10000, m = 2.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>

using std::vector;

typedef unsigned long long u64;

static const uint32_t BASE = 1000000000u;  // 10^9
static const int DIG = 9;

struct Big {
    vector<uint32_t> a;  // little endian, base 1e9, no leading zero limbs
    Big() {}
    explicit Big(u64 v) { while (v) { a.push_back((uint32_t)(v % BASE)); v /= BASE; } }
    void trim() { while (!a.empty() && a.back() == 0) a.pop_back(); }
    bool zero() const { return a.empty(); }
};

static int cmpBig(const Big &x, const Big &y) {
    if (x.a.size() != y.a.size()) return x.a.size() < y.a.size() ? -1 : 1;
    for (size_t i = x.a.size(); i-- > 0;)
        if (x.a[i] != y.a[i]) return x.a[i] < y.a[i] ? -1 : 1;
    return 0;
}

// x * BASE^k
static Big shiftBig(const Big &x, int k) {
    Big r;
    if (x.a.empty()) return r;
    r.a.assign(x.a.size() + (size_t)k, 0);
    for (size_t i = 0; i < x.a.size(); ++i) r.a[i + (size_t)k] = x.a[i];
    return r;
}

static Big mulBig(const Big &x, const Big &y) {
    if (x.a.empty() || y.a.empty()) return Big();
    size_t n = x.a.size(), m = y.a.size();
    vector<uint32_t> r(n + m, 0);
    for (size_t i = 0; i < n; ++i) {
        u64 ai = x.a[i], carry = 0;
        for (size_t j = 0; j < m; ++j) {
            u64 cur = ai * (u64)y.a[j] + r[i + j] + carry;
            r[i + j] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        for (size_t k = i + m; carry; ++k) {
            u64 cur = (u64)r[k] + carry;
            r[k] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
    }
    Big res; res.a.swap(r); res.trim();
    return res;
}

// x^2, exploiting symmetry (about half the work of mulBig)
static Big sqrBig(const Big &x) {
    size_t n = x.a.size();
    if (n == 0) return Big();
    vector<uint32_t> r(2 * n, 0);
    for (size_t i = 0; i < n; ++i) {
        u64 ai = x.a[i];
        u64 cur = ai * ai + r[2 * i];
        r[2 * i] = (uint32_t)(cur % BASE);
        u64 carry = cur / BASE;
        for (size_t j = i + 1; j < n; ++j) {
            cur = 2 * ai * (u64)x.a[j] + r[i + j] + carry;
            r[i + j] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
        for (size_t k = i + n; carry; ++k) {
            cur = (u64)r[k] + carry;
            r[k] = (uint32_t)(cur % BASE);
            carry = cur / BASE;
        }
    }
    Big res; res.a.swap(r); res.trim();
    return res;
}

// x - y, requires x >= y
static Big subBig(const Big &x, const Big &y) {
    vector<uint32_t> r(x.a.size(), 0);
    long long borrow = 0;
    for (size_t i = 0; i < x.a.size(); ++i) {
        long long cur = (long long)x.a[i] - borrow - (i < y.a.size() ? (long long)y.a[i] : 0);
        if (cur < 0) { cur += (long long)BASE; borrow = 1; } else borrow = 0;
        r[i] = (uint32_t)cur;
    }
    Big res; res.a.swap(r); res.trim();
    return res;
}

static Big powBig(Big base, int e) {  // base^e, e >= 1
    Big r((u64)1);
    while (e > 0) {
        if (e & 1) r = mulBig(r, base);
        e >>= 1;
        if (e) base = sqrBig(base);
    }
    return r;
}

// v = v*BASE^m + (grp[j],...,grp[j+m-1]) read most significant group first
static void appendGroups(Big &v, const vector<uint32_t> &grp, size_t j, int m) {
    size_t old = v.a.size();
    v.a.resize(old + (size_t)m, 0);
    for (size_t i = old; i-- > 0;) v.a[i + (size_t)m] = v.a[i];
    for (int i = 0; i < m; ++i) v.a[(size_t)i] = 0;
    for (int i = 0; i < m; ++i) v.a[(size_t)(m - 1 - i)] = grp[j + (size_t)i];
    v.trim();
}

// v = M * BASE^K + (rest < BASE^K); M is the leading value of up to 3 limbs
static void topMant(const Big &v, long double &M, long long &K) {
    size_t n = v.a.size();
    if (n == 0) { M = 0.0L; K = 0; return; }
    if (n >= 3) {
        M = ((long double)v.a[n - 1] * (long double)BASE + (long double)v.a[n - 2])
            * (long double)BASE + (long double)v.a[n - 3];
        K = (long long)(n - 3);
    } else if (n == 2) {
        M = (long double)v.a[1] * (long double)BASE + (long double)v.a[0];
        K = 0;
    } else {
        M = (long double)v.a[0];
        K = 0;
    }
}

int main() {
    int m;
    static char sbuf[40005];
    if (scanf("%d", &m) != 1) return 0;
    if (scanf("%s", sbuf) != 1) return 0;

    char *s = sbuf;
    while (*s == '0' && *(s + 1)) ++s;               // strip leading zeros
    int L = (int)strlen(s);

    if (m <= 1) { printf("%s\n", s); return 0; }     // n^(1/1) = n, covers n = 0
    if (L == 1 && s[0] == '0') { printf("0\n"); return 0; }

    int G = (L + DIG - 1) / DIG;                     // groups of n
    int RG = (G + m - 1) / m;                        // groups of the answer
    int totalGroups = RG * m;                        // padded group count
    int totalDigits = totalGroups * DIG;

    vector<uint32_t> grp((size_t)totalGroups, 0);
    int pad = totalDigits - L;
    for (int g = 0; g < totalGroups; ++g) {
        uint32_t v = 0;
        for (int t = 0; t < DIG; ++t) {
            int pos = g * DIG + t - pad;
            v = v * 10u + (uint32_t)((pos >= 0) ? (s[pos] - '0') : 0);
        }
        grp[(size_t)g] = v;
    }

    Big P;    // value of the groups consumed so far
    Big R;    // P - x^m
    Big x;    // floor(P^(1/m))

    for (int j = 1; j <= RG; ++j) {
        appendGroups(P, grp, (size_t)(j - 1) * (size_t)m, m);
        Big t = R;                                   // t = R*B^m + tail = P - A^m
        appendGroups(t, grp, (size_t)(j - 1) * (size_t)m, m);

        Big A = shiftBig(x, 1);                      // A = B*x_j

        // cache: curPow = (A + curD)^m
        Big curPow;
        u64 curD = 0;
        bool curValid = false;
        auto getPow = [&](u64 dd) -> const Big & {
            if (curValid && curD == dd) return curPow;
            Big X = A;
            if (X.a.empty()) X.a.push_back(0);
            X.a[0] = (uint32_t)dd;
            X.trim();
            curPow = powBig(X, m);
            curD = dd;
            curValid = true;
            return curPow;
        };
        auto feasible = [&](u64 dd) -> bool { return cmpBig(getPow(dd), P) <= 0; };

        u64 d = 0;
        bool needSearch = false;
        u64 searchLo = 0, searchHi = 0;

        if (j <= 3) {
            needSearch = true; searchLo = 0; searchHi = (u64)BASE - 1;
        } else {
            long double Mt, Ma;
            long long Kt, Ka;
            topMant(t, Mt, Kt);
            topMant(A, Ma, Ka);
            // log10(d) = log10(Mt/(m*Ma^(m-1))) + 9*(Kt - Ka*(m-1))
            long double log10d = (log10l(Mt) + 9.0L * (long double)Kt)
                               - log10l((long double)m)
                               - (long double)(m - 1) * (log10l(Ma) + 9.0L * (long double)Ka);
            if (log10d >= 9.0L) d = (u64)BASE - 1;
            else if (log10d <= -1.0L) d = 0;
            else {
                long double est = powl(10.0L, log10d);
                if (est < 0.0L) est = 0.0L;
                if (est > (long double)(BASE - 1)) est = (long double)(BASE - 1);
                d = (u64)est;   // floor: d = floor(t/(m*A^(m-1))), never overshoots
            }
            // walk down to a feasible d (the estimate may overshoot a little)
            int guard = 0;
            while (!feasible(d)) {
                if (d == 0) break;
                --d;
                if (++guard > 6) {                   // too far: search [0,est]
                    searchLo = 0; searchHi = d + 1; needSearch = true;
                    break;
                }
            }
        }

        if (needSearch) {                            // exact binary search
            u64 lo = searchLo, hi = searchHi;
            while (lo < hi) {
                u64 mid = lo + (hi - lo + 1) / 2;
                if (feasible(mid)) lo = mid; else hi = mid - 1;
            }
            d = lo;
        } else {
            // Certificate for maximality: for d already feasible,
            //   (A+d+1)^m - (A+d)^m >= m*A^(m-1)   (convexity)
            // so if the remainder P-(A+d)^m is smaller than m*A^(m-1), no
            // larger digit can fit.  A_lo = A with its low limbs dropped is a
            // lower bound of A, hence m*A_lo^(m-1) is a safe lower bound.
            Big gap;
            {
                size_t na = A.a.size();
                Big topv((u64)A.a[na - 1]);
                Big p = (m - 1 > 0) ? powBig(topv, m - 1) : Big((u64)1);
                p = mulBig(p, Big((u64)m));
                gap = shiftBig(p, (int)(na - 1) * (m - 1));
            }
            int guard = 0;                           // climb to the largest one
            for (;;) {
                if (d + 1 >= (u64)BASE) break;
                if (cmpBig(subBig(P, getPow(d)), gap) < 0) break;
                if (!feasible(d + 1)) break;
                ++d;
                if (++guard > 6) {
                    u64 lo = d, hi = (u64)BASE - 1;
                    while (lo < hi) {
                        u64 mid = lo + (hi - lo + 1) / 2;
                        if (feasible(mid)) lo = mid; else hi = mid - 1;
                    }
                    d = lo;
                    break;
                }
            }
        }

        Big Xp = getPow(d);                          // deep copy of the cached power
        Big X = A;
        if (X.a.empty()) X.a.push_back(0);
        X.a[0] = (uint32_t)d;
        X.trim();
        R = subBig(P, Xp);
        x = X;
    }

    static char out[40005];
    int len;
    if (x.a.empty()) { out[0] = '0'; len = 1; }
    else {
        len = snprintf(out, sizeof(out), "%u", (unsigned)x.a.back());
        for (size_t i = x.a.size() - 1; i-- > 0;)
            len += snprintf(out + len, sizeof(out) - (size_t)len, "%09u", (unsigned)x.a[i]);
    }
    out[len] = '\0';
    printf("%s\n", out);
    return 0;
}
