/* LOJ #2481 "CEOI2017" Sure Bet
 *
 * Statement (paraphrase): there are n bulbs of class A and n bulbs of class B, each with a
 * real-valued weight (at most 4 decimals). You may pick any subset of all 2n bulbs; every
 * picked bulb costs 1. Then the system picks one class uniformly at random and lights ALL
 * bulbs of that class; you earn the weights of the picked bulbs that belong to the lit class.
 * Maximize the guaranteed (i.e. worse-case) profit. Print exactly 4 decimals.
 *
 * ---------------------------------------------------------------- Model
 *
 * Let S_A, S_B be the picked sets. The two possible outcomes are
 *     X = sum_{i in S_A} A_i - (|S_A| + |S_B|)
 *     Y = sum_{i in S_B} B_i - (|S_A| + |S_B|)
 * and the goal is max min(X, Y).
 *
 * [Lemma 1] With |S_A| = k and |S_B| = l fixed, taking the k largest A's and the l largest
 * B's is optimal.
 *   Proof: the cost depends only on the counts, and each term of the revenue is monotone in
 *   the weight of a picked bulb. Replacing a picked bulb by an unpicked heavier one of the
 *   same class does not decrease the corresponding revenue and leaves the other one intact,
 *   hence min(X,Y) does not decrease. Repeat until the top k (resp. top l) are picked.
 *   With A, B sorted descending and prefix sums SA(k), SB(l):
 *       F(k,l) = min( SA(k), SB(l) ) - (k + l).
 *   Answer = max over 0 <= k,l <= n of F(k,l); it is >= 0 because k = l = 0 (pick nothing).
 *
 * [Lemma 2] For a fixed k only two candidates for l have to be examined:
 *   l0 and min(lH, l0-1), where
 *     l0 = smallest l with SB(l) >= SA(k)   (if none exists, l0 = n+1),
 *     H(l) = SB(l) - l   (cost 1 folded into the same scale),
 *     lH = an argmax of H.
 *   Proof: for l < l0 we have SB(l) < SA(k), so min(...) = SB(l) and F = H(l) - k.
 *   For l >= l0 we have min(...) = SA(k), so F = SA(k) - k - l, strictly decreasing in l,
 *   hence its maximum on that range is at l = l0.
 *   H is discretely concave: H(l) - H(l-1) = B_(l) - 1, and B is sorted descending, so the
 *   marginal is non-increasing. A concave (unimodal) function reaches its maximum over the
 *   prefix [0, l0-1] at min(lH, l0-1). Therefore only those two l values are needed.
 *
 * [Lemma 3] SA(k) is non-decreasing in k (A_i >= 1.0 > 0), therefore l0 is non-decreasing in
 *   k and a single advancing pointer finds all l0 in O(n) total.
 *   Overall: O(n log n) time (dominated by sorting), O(n) memory.
 *
 * ---------------------------------------------------------------- Precision
 *
 * Weights have at most 4 decimals and are <= 1000.0, so 1e-4 is used as the integer unit:
 * each weight is parsed from its decimal text into weight * 10000 exactly (no double at all),
 * and the cost 1 becomes 10000. The whole computation is exact in int64, and the answer is a
 * multiple of 1e-4, so "exactly four decimals" is printed directly from integers -- no
 * floating point error and no rounding at all.
 * Magnitudes: SA/SB <= 1e5 * 1e7 = 1e12, safe for int64 (about 9.2e18).
 *
 * Notes: judgeInfo has no fileIo field, so this is a standard-IO problem (no file streams).
 * The source is pure ASCII. No <cmath> is needed: there is no floating point anywhere.
 * No modular arithmetic, hence no inverse / non-prime modulus issue.
 */
#include <cstdio>
#include <vector>
#include <algorithm>

static const long long UNIT = 10000LL; /* integer representation of 1.0 */

/* Parse a decimal such as "-12.3456" exactly into an integer counted in 1e-4 units.
 * Returns false when no token could be read. */
static bool readScaled(long long &out) {
    char buf[64];
    if (scanf("%63s", buf) != 1) return false;
    int i = 0;
    bool neg = false;
    if (buf[i] == '-') { neg = true; ++i; }
    else if (buf[i] == '+') { ++i; }
    long long ip = 0;
    while (buf[i] >= '0' && buf[i] <= '9') { ip = ip * 10 + (buf[i] - '0'); ++i; }
    long long frac = 0;
    long long w = 1000; /* weight of the first decimal digit, in 1e-4 units */
    if (buf[i] == '.') {
        ++i;
        while (buf[i] >= '0' && buf[i] <= '9' && w > 0) {
            frac += (long long)(buf[i] - '0') * w;
            w /= 10;
            ++i;
        }
        /* The statement guarantees at most 4 decimals; extra digits are ignored. */
    }
    out = ip * UNIT + frac;
    if (neg) out = -out;
    return true;
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("0.0000\n"); return 0; } /* n >= 1 is guaranteed by the statement */

    std::vector<long long> A((size_t)n), B((size_t)n);
    for (int i = 0; i < n; ++i) {
        /* The statement guarantees exactly n well-formed pairs. The fallback only keeps the
         * slot initialised (instead of undefined) and is unreachable for valid input; it is
         * not a clamp: nothing is ever rounded or bounded. */
        if (!readScaled(A[(size_t)i])) A[(size_t)i] = 0;
        if (!readScaled(B[(size_t)i])) B[(size_t)i] = 0;
    }
    std::sort(A.begin(), A.end(), std::greater<long long>());
    std::sort(B.begin(), B.end(), std::greater<long long>());

    std::vector<long long> SA((size_t)n + 1, 0), SB((size_t)n + 1, 0);
    for (int i = 0; i < n; ++i) {
        SA[(size_t)i + 1] = SA[(size_t)i] + A[(size_t)i];
        SB[(size_t)i + 1] = SB[(size_t)i] + B[(size_t)i];
    }

    /* lH: an argmax of H(l) = SB(l) - l*UNIT */
    int lH = 0;
    for (int l = 1; l <= n; ++l) {
        if (SB[(size_t)l] - (long long)l * UNIT >
            SB[(size_t)lH] - (long long)lH * UNIT) lH = l;
    }

    long long best = 0; /* picking nothing gives min(0,0) - 0 = 0 */
    int l0 = 0;
    for (int k = 0; k <= n; ++k) {
        while (l0 <= n && SB[(size_t)l0] < SA[(size_t)k]) ++l0;

        /* Candidate 1: l in [0, l0-1]; F = H(l) - k, maximized at l = min(lH, l0-1). */
        int c1 = std::min(lH, l0 - 1);
        if (c1 >= 0) {
            long long v = (SB[(size_t)c1] - (long long)c1 * UNIT) - (long long)k * UNIT;
            if (v > best) best = v;
        }
        /* Candidate 2: l in [l0, n]; F decreases in l, so the best is l = l0. */
        if (l0 <= n) {
            long long v = (SA[(size_t)k] - (long long)k * UNIT) - (long long)l0 * UNIT;
            if (v > best) best = v;
        }
    }

    printf("%lld.%04lld\n", best / UNIT, best % UNIT);
    return 0;
}
