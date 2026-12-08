// LOJ #2127 "HAOI2015" -- bitwise OR
// ===========================================================================
// Problem.  Start with x = 0.  Each second we pick a mask T in [0, 2^n-1] at
// random with the given distribution p[0..2^n-1] (0 <= p[T] <= 1, sum p = 1)
// and do x <- x | T.  Find the expected number of seconds until x = 2^n - 1.
// Print "INF" when it is impossible.  n <= 20, judged with absolute or
// relative error <= 1e-6.
//
// ---------------------------------------------------------------------------
// Derivation (the whole solution is this derivation; nothing else happens)
// ---------------------------------------------------------------------------
// Let t_i be the first time at which bit i shows up in x (t_i = +inf if bit i
// never shows up).  The answer is E[ max_i t_i ].
//
// (1) min-max inclusion-exclusion.  For any family of random variables with
//     finite expectations,
//         E[max_{i in S} t_i] = sum_{nonempty S} (-1)^(|S|+1) E[min_{i in S} t_i].
//     Proof sketch: for a fixed integer k the events {t_i <= k} satisfy the
//     usual inclusion-exclusion
//         P[max <= k] = sum_{nonempty S} (-1)^(|S|+1) P[min_{i in S} <= k],
//     and E[max] = sum_{k>=0} P[max > k], E[min] = sum_{k>=0} P[min > k];
//     summing the identity over k gives (1) (all sums are absolutely
//     convergent because the expectations are finite).
//
// (2) Fix a non-empty set S of bits.  "Some bit of S appears in this step"
//     has the same probability every step, independently, namely
//         r_S = P(T & S != 0) = total - sum_{T subset of (~S)} p[T]
//                             = total - f[full ^ S],
//     where full = 2^n - 1, f[U] = sum_{T subset of U} p[T], and
//     total = sum_T p[T] (equal to 1 by the statement; computed rather than
//     assumed, so no property of the input is silently taken for granted).
//     Therefore min_{i in S} t_i counts the steps up to the first success:
//         E[min_{i in S} t_i] = 1 / r_S.
//
// (3) All f[U] come from the subset zeta transform (SOS DP):
//         for b in 0..n-1:
//             for U with bit b set: f[U] += f[U ^ (1 << b)]
//     O(n 2^n) time, O(2^n) memory.
//
// (4) answer = sum_{nonempty S} (-1)^(|S|+1) / (total - f[full ^ S]).
//
// ---------------------------------------------------------------------------
// Feasibility test (INF), exact, without any epsilon
// ---------------------------------------------------------------------------
// E[max] is finite iff every bit belongs to at least one mask with p > 0,
// i.e. iff  (OR of all masks with p > 0) == full.
// That is an integer test on the mask indices, so it needs neither a floating
// point tolerance nor clamping.  If the test passes then every r_S with S
// non-empty is at least the smallest positive p, hence positive; so every
// division in (4) is legal.  (A probability below the relative resolution of
// the accumulator cannot be distinguished from 0; such input would make the
// answer astronomically large and does not occur in practice.)
//
// ---------------------------------------------------------------------------
// Complexity / precision (why long double AND compensated summation)
// ---------------------------------------------------------------------------
// Time O(n 2^n) (2.1e7 additions for n = 20), memory 2^n long doubles (16 MiB
// on x86-64).  Both are well inside the 1 s / 256 MiB limits.
//
// The answer is a sum of 2^n terms with alternating signs, and every term is
// 1/r_S.  For instance with a bit that only one rare mask can provide,
// r_S ~ 1e-6 for half of the subsets, so single terms reach ~1e6 and the
// relative error of a term is (error of r_S)/r_S -- an amplification of 1/r_S
// on top of the rounding of r_S.  Hence r_S must be accurate in *absolute*
// terms, and that is where naive code loses the answer:
//   * r_S = total - f[full ^ S] needs "total" to almost full precision.  A
//     naive accumulation of 2^n probabilities of size 2^-n has an error of
//     about 1e-13 (64-bit), which is 1e-7 relative for r_S ~ 1e-6 and, after
//     the amplification above, 1e-5 relative in the final answer -- measured
//     below, and not enough for the required 1e-6.  So "total" is accumulated
//     with Neumaier compensation, which makes its error ~1 ulp.
//   * the zeta transform itself contributes ~n * eps of absolute error to
//     f[U], so long double (80-bit on x86-64 g++, eps = 1.1e-19) is used
//     instead of double: with 64-bit arithmetic the residual error after
//     compensating "total" is ~1e-10 relative, and 80-bit arithmetic is 2048
//     times finer, i.e. ~1e-13 relative.
// Measured (64-bit long double, macOS/arm64, worst artificial instance with a
// bit whose only mask has p = 1e-6 and answer ~1e6): relative error 8e-11
// against a 40-digit decimal reference; for the plain-sum version of the same
// program the error is 1.4e-5.  See the verification notes filed next to the
// statement (work/easy/loj2127_statement.md).
// ===========================================================================

#include <cstdio>
#include <cmath>
#include <vector>

// Neumaier compensated summation: s + comp is the accurate sum.
static void add_comp(long double &s, long double &comp, long double x) {
    const long double t = s + x;
    if (std::fabs(s) >= std::fabs(x)) comp += (s - t) + x;
    else                              comp += (x - t) + s;
    s = t;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) {                 // target 2^0 - 1 = 0 is already reached
        printf("0.0000000000\n");
        return 0;
    }
    const int full = (1 << n) - 1;
    const size_t m = size_t(1) << n;

    std::vector<long double> f(m, 0.0L);
    long double total = 0.0L, tcomp = 0.0L;
    int reach = 0;                // OR of every mask with p > 0
    for (size_t i = 0; i < m; i++) {
        double v = 0.0;
        if (scanf("%lf", &v) != 1) v = 0.0;          // defensive: short input
        f[i] = (long double)v;
        add_comp(total, tcomp, (long double)v);
        if (v > 0.0) reach |= (int)i;
    }
    if (reach != full) {          // exact test, see the derivation above
        printf("INF\n");
        return 0;
    }
    const long double tot = total + tcomp;           // total = sum_T p[T]

    for (int b = 0; b < n; b++) { // subset zeta transform
        const size_t step = size_t(1) << b;
        for (size_t mask = 0; mask < m; mask++)
            if (mask & step) f[mask] += f[mask ^ step];
    }

    long double ans = 0.0L;
    for (int S = 1; S <= full; S++) {
        const int U = full ^ S;
        const long double r = tot - f[U];            // r_S
        if (!(r > 0.0L)) {        // unreachable after the reach test
            printf("INF\n");
            return 0;
        }
        const long double term = 1.0L / r;
        if (__builtin_popcount((unsigned)S) & 1) ans += term;
        else                                     ans -= term;
    }
    printf("%.10Lf\n", ans);
    return 0;
}
