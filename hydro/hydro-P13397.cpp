// Luogu P13397 / Hydro luogu-P13397 -- [GCJ 2010 #1C] Load Testing
//
// PROBLEM
//   The true capacity M is an integer with L <= M < P (we know the site
//   serves L users and fails at P).  One load test picks an integer X and
//   reports whether M >= X or M < X.  We must finish knowing an integer a
//   with a <= M < a*C ("within a factor C").  Minimise, in the worst case,
//   the number of tests.
//
// DERIVATION
//   Invariant: after any sequence of answers the remaining uncertainty is an
//   integer interval [lo, hi) with lo <= M < hi.  The answer "M >= X" keeps
//   [X, hi), the answer "M < X" keeps [lo, X), so every test replaces one
//   interval by one of its two halves.  Stopping is legal iff the interval
//   [lo, hi) admits a <= M < a*C for every M it contains, which for integer
//   lo is equivalent to
//
//        hi <= lo*C                                        (goal)
//
//   (a = lo: lo <= M always, and M < hi <= lo*C).  Conversely if hi > lo*C
//   then M = lo and M = hi-1 are both still possible and no single a works
//   for both, so the condition is exact.
//
//   Let G(k) be the largest ratio hi/lo of an interval that k tests can
//   always resolve.
//     k = 0: exactly the intervals with hi/lo <= C, hence G(0) = C.
//     k >= 1: the first test X splits [lo, hi) into [lo, X) and [X, hi).
//     Both children must be resolvable with k-1 tests, i.e.
//          X <= lo*G(k-1)   and   hi <= X*G(k-1).
//     The second bound is the binding one, so hi/lo <= G(k-1)^2, i.e.
//     G(k) <= G(k-1)^2.
//   The bound is attained: if hi <= lo*G^2 with G = G(k-1) (an integer,
//   since G(0) = C), either hi <= lo*G (already done in k-1 tests) or
//          lo < X := lo*G < hi
//     and then [lo, X) has ratio exactly G while [X, hi) has ratio
//     hi/X <= lo*G^2/(lo*G) = G, so both are resolved in k-1 more tests.
//   Hence G(k) = C^(2^k) by induction.
//
//   Therefore the answer for (L, P, C) is the smallest k >= 0 with
//        L * C^(2^k) >= P.
//   Since L >= 1 we can square a running product reach = C^(2^k) and stop as
//   soon as reach >= ceil(P/L); that test is identical to reach*L >= P and
//   keeps every intermediate value below P^2 <= 1e18, so no overflow occurs
//   in 64 bits and no floating point is involved.
//
// COMPLEXITY
//   reach at least doubles its exponent per step, so the loop runs
//   k = ceil(log2(log_C(P/L))) <= 5 times for P <= 1e9, C >= 2:
//   O(T log log P) time in total and O(1) extra memory.  Worst case is
//   T = 1000, i.e. a few thousand integer operations -- far inside the
//   3 s / 1 GiB limits.
//
// STANDARD I/O ONLY.  Test values are formatted "Case #x: y".
#include <cstdio>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        long long L, P, C;
        if (scanf("%lld %lld %lld", &L, &P, &C) != 3) return 0;

        // need = ceil(P / L) = smallest integer t with t*L >= P.
        // P + L - 1 <= 2e9, safe in long long.
        long long need = (P + L - 1) / L;

        long long reach = C;  // C^(2^answer)
        int answer = 0;
        while (reach < need) {
            reach *= reach;   // exponent doubles: C^(2^k) -> C^(2^(k+1))
            ++answer;         // reach < need < 1e9 here, so reach^2 < 1e18
        }
        printf("Case #%d: %d\n", tc, answer);
    }
    return 0;
}
