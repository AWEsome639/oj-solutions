// LibreOJ 2112 -- "HNOI2015" King Arthur
// displayId 2112, API id 2112 (getProblem returns meta.id = meta.displayId =
// 2112, so there is no 367-style id mismatch).
// AC 215 / 381 = 56.43% (live queryProblemSet, 2026-12-05).
//
// Statement (exact).  There are n cards in a fixed order and r rounds.  In
// every round the system scans cards 1..n in order:
//   * an already-activated card is skipped (the round does NOT end) and the
//     scan continues with the next card;
//   * an unactivated card i fires with probability p_i.  If it fires it deals
//     d_i damage and the round ends immediately; if it does not fire the scan
//     continues with card i+1;
//   * after card n the round ends.
// Cards do not reset between rounds.  Print E[total damage], relative error
// <= 1e-8.  Fifteen decimals are printed on purpose: the statement suggests
// ten, but a 10-decimal output carries up to 5e-11 absolute rounding error.
// A legal input such as n = 1, p = 0.0001, d = 1, r = 1 has expectation 1e-4,
// where 5e-11 absolute is 5e-7 relative and would break the 1e-8 bound.
// Fifteen decimals give 5e-16 absolute error, i.e. at most 5e-12 relative
// for that 1e-4 answer; larger answers are accurate by even more.
//
// Key observation.  A round ends exactly when one card fires, so a round
// reaches card i (the scan looks at it) iff during that round none of the
// cards 1..i-1 fires.  Let A(i-1) be the total number of cards among 1..i-1
// that fire in the whole game.  Every firing ends its own round and no round
// contains two firings, hence exactly A(i-1) of the r rounds end before card
// i is reached and card i is reached in exactly
//        G_i = r - A(i-1)
// rounds.  The card's own coin flips are independent of all cards before it,
// and while it has not fired yet each reach is one independent attempt with
// success probability p_i.  Therefore
//        P(card i fires | A(i-1) = j) = 1 - (1-p_i)^(r-j),
// with the convention that j = r gives probability 0 (no round reaches it).
//
// DP.  f[j] = probability that exactly j of the cards processed so far have
// fired (necessarily j <= r, because each firing consumes a whole round).
// Processing card i (0-based), with q = 1 - p_i and old f:
//     ans += d_i * sum_j f[j] * (1 - q^(r-j))
//     f'[j]   += f[j] * q^(r-j)                  (card i does not fire)
//     f'[j+1] += f[j] * (1 - q^(r-j))            (card i fires)
// for j = 0..min(i, r).  q^(r-j) = 1 iff j = r, so the firing probability is
// 0 there, as the observation requires.  The update must run j downwards: the
// ascending order would let f'[j-1] written in this step be read as the old
// f[j-1] (the usual 0/1-knapsack in-place trap).
//
// Correctness proof (induction on the number of processed cards).
// Base: before any card, f[0] = 1 = P(A(0) = 0), which is exact.
// Step: assume f is the exact law of A(i-1).  Conditioned on A(i-1) = j, the
// key observation gives G_i = r - j reaches and, since card i's coins are
// independent of cards 1..i-1, its number of attempts is the first success
// among G_i independent Bernoulli(p_i) trials; the firing probability is thus
// exactly 1 - (1-p_i)^(r-j).  A(i) = A(i-1) + [card i fires], so summing the
// two disjoint cases over j yields the exact law of A(i), proving the
// transition.  The contribution added before the transition equals
// d_i * P(card i fires) by the same conditioning, and E[total damage] is the
// sum of these terms by linearity of expectation.  The running ans is exactly
// that sum, and nothing is clamped, rounded early, or post-adjusted.
//
// Numerics.  Every weight is a product/sum of numbers in [0,1]; the only
// cancellation is 1 - q^k with q^k in [0,1].  Per test at most about
// n*(r + 2*min(n,r)) <= 220*(132 + 264) ~ 87k operations, and double (53-bit)
// error per operation is ~1e-16 relative; the worst-case accumulation bound
// over ~87k operations is ~1e-11 relative (typical error ~1e-14), both far
// below the checker tolerance 1e-8.  For the smallest
// legal p = 0.0001 and k = 1, 1 - (1-p) has relative error ~3e-12, still well
// inside tolerance.  The print format is %.15f for the reason given above;
// the value itself is never rounded to fewer digits before printing.
//
// Complexity.  O(n*r) time and O(r) memory per test case, O(T*n*r) total;
// T <= 444, n <= 220, r <= 132.  No bit shifts, no math library functions,
// plain C++14, ASCII only.

#include <cstdio>
#include <cstring>

namespace {
const int MAXR = 132;      // r <= 132; index r is the largest exponent used
double f[MAXR + 2];        // f[j] = P(exactly j cards fired among processed)
double qpow_[MAXR + 2];    // qpow_[k] = (1-p)^k for the current card
}  // namespace

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int n, r;
        if (scanf("%d %d", &n, &r) != 2) return 0;
        memset(f, 0, sizeof(f));
        f[0] = 1.0;
        double ans = 0.0;
        for (int i = 0; i < n; ++i) {
            double p;
            int d;
            if (scanf("%lf %d", &p, &d) != 2) return 0;
            const double q = 1.0 - p;
            double qk = 1.0;
            for (int k = 0; k <= r; ++k) {  // qpow_[k] = q^k, built exactly
                qpow_[k] = qk;
                qk *= q;
            }
            const int hi = (i < r ? i : r);   // max possible A(i-1)
            double pFire = 0.0;
            for (int j = 0; j <= hi; ++j)
                pFire += f[j] * (1.0 - qpow_[r - j]);
            ans += pFire * static_cast<double>(d);
            const int hi2 = (i + 1 < r ? i + 1 : r);  // max possible A(i)
            for (int j = hi2; j >= 0; --j) {          // descending: old f only
                double v = 0.0;
                if (j <= hi) v += f[j] * qpow_[r - j];
                if (j >= 1 && j - 1 <= hi)
                    v += f[j - 1] * (1.0 - qpow_[r - (j - 1)]);
                f[j] = v;
            }
        }
        printf("%.15f\n", ans);
    }
    return 0;
}
