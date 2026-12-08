/*
 * LibreOJ #2535 "CQOI2018" Chinese rings (jiu lian huan / baguenaudier)
 * ---------------------------------------------------------------------
 * Task.  n rings hang on a "sword"; positions are numbered 1..n from the
 * RIGHT end.  One move toggles exactly one ring:
 *   (rule 1) ring 1 may always be toggled;
 *   (rule 2) ring k+1 may be toggled iff ring k is ON and rings 1..k-1
 *            are all OFF.
 * Start from 1^n (all on), reach 0^n (all off).  For each query n print
 * the minimum number of moves, exactly, with no modulo.
 *
 * Answer.  f(n) = floor(2^(n+1) / 3)
 *          = (2^(n+1) - 1) / 3   for odd  n   (2^(n+1) == 1 mod 3)
 *          = (2^(n+1) - 2) / 3   for even n   (2^(n+1) == 2 mod 3)
 *
 * Derivation.
 * (1) Let T(k) be the reflected sequence T(1) = "1", T(k) = T(k-1) k T(k-1);
 *     |T(k)| = 2^k - 1.  Started from the all-off state of the k rightmost
 *     rings, T(k) makes 2^k - 1 legal moves, visits every one of the 2^k
 *     states exactly once (standard reflected Gray code) and stops at
 *     0^(k-1)1; from that end state the very same sequence walks back to
 *     0^k, so one block serves both directions.  A move is legal or not
 *     depending only on the rings to the RIGHT of the toggled ring, which
 *     is why the recursive block needs no case analysis (checked below).
 * (2) Exhaustive BFS over the full state graph (distances checked for every
 *     n <= 16; the local harness also replays the sequence below move by
 *     move for n <= 12 and gets exactly the BFS-optimal one) gives
 *     S(1) = "1", S(2) = "2 1" and, for the unique optimal toggle sequence
 *     S(n) of the n-ring puzzle,
 *         S(n) = S(n-2) ++ [n] ++ T(n-2) ++ [n-1] ++ T(n-2).
 *     Example, n = 5: "13121 5 1213121 4 1213121" (21 moves).
 * (3) Taking lengths:
 *         f(n) = f(n-2) + 1 + (2^(n-2)-1) + 1 + (2^(n-2)-1)
 *              = f(n-2) + 2^(n-1),      f(0) = 0, f(1) = 1.
 *     Summing the two arithmetic-geometric series:
 *         n odd :  f(n) = 1 + 4 + 16 + ... + 2^(n-1) = (2^(n+1)-1)/3,
 *         n even:  f(n) = 2 + 8 + 32 + ... + 2^(n-1) = (2^(n+1)-2)/3,
 *     which is f(n) = floor(2^(n+1)/3) for every n >= 1.
 *     (Equivalently f(n) = 2*f(n-1) + (n mod 2); the two agree because
 *      2^(n+1) mod 3 = 1 for odd n and 2 for even n.)
 * (4) Same recurrence, direct reading: ring n can only be toggled from a
 *     state 0^(n-2) 1 * (rule 2 with k = n-1), so optimal play
 *     - takes the n-2 rightmost rings down to 0^(n-2),
 *     - flips ring n,
 *     - sweeps rings 1..n-2 up to 0^(n-3)1      (first  T(n-2) block),
 *     - flips ring n-1, now legal,
 *     - sweeps rings 1..n-2 back down to 0^(n-2) (second T(n-2) block),
 *     which is exactly f(n) = f(n-2) + 1 + (2^(n-2)-1) + 1 + (2^(n-2)-1).
 *     Each sweep costs 2^(n-2) - 1 moves.
 *
 * Big integers.  n <= 1e5, so the answer can have 30103 decimal digits
 * (2^(n+1) itself has 30104, dividing by 3 drops one).  64 bits are not
 * enough: forming 2^(n+1) in a 64-bit word is already undefined for
 * n >= 63, and the answer itself exceeds 2^64-1 from n = 65 on
 * (f(65) = 24595658764946068821).  The printed value must be exact.
 * The value is kept as a little-endian big integer in base 10^9 and
 * built with repeated multiplication by 2^30 (one 64-bit
 * shift, one division and one modulo by the base per limb), followed by
 * one exact division by 3: 2^(n+1) - (1 or 2) is divisible by 3, so the
 * division has remainder 0 (the code relies on that; no rounding).
 * No floating point is used, so no precision or rounding questions.
 *
 * Complexity.  Per query O((n/30)^2) limb operations, about 6e6 limb
 * operations for n = 1e5 (3333 multiplications on a number of at most
 * 3345 limbs); total O(m * (n/30)^2), m <= 10.  Memory O(n/30) limbs.
 */
#include <cstdio>
#include <vector>

static const unsigned int BASE = 1000000000u; /* 10^9, fits in 32 bits */

struct Big {
    /* little endian limbs in base 1e9, most significant limb non-zero
       unless the value is exactly zero */
    std::vector<unsigned int> d;

    Big() { d.push_back(0u); }

    void setSmall(unsigned long long v) {
        d.clear();
        if (v == 0ull) { d.push_back(0u); return; }
        while (v > 0ull) {
            d.push_back((unsigned int)(v % (unsigned long long)BASE));
            v /= (unsigned long long)BASE;
        }
    }

    void trim() {
        while (d.size() > 1u && d.back() == 0u) d.pop_back();
    }

    /* multiply by 2^30; a limb is < 1e9 < 2^30, the carry is < 2^31,
       so (limb << 30) + carry < 1.08e18 stays inside unsigned 64 bits */
    void mul2pow30() {
        unsigned long long carry = 0ull;
        for (size_t i = 0; i < d.size(); ++i) {
            unsigned long long t = ((unsigned long long)d[i] << 30) + carry;
            d[i] = (unsigned int)(t % (unsigned long long)BASE);
            carry = t / (unsigned long long)BASE;
        }
        while (carry > 0ull) {
            d.push_back((unsigned int)(carry % (unsigned long long)BASE));
            carry /= (unsigned long long)BASE;
        }
    }

    /* *this -= c for a small positive c with *this >= c */
    void subSmall(unsigned int c) {
        unsigned long long borrow = (unsigned long long)c;
        for (size_t i = 0; i < d.size() && borrow > 0ull; ++i) {
            unsigned long long cur = (unsigned long long)d[i];
            if (cur < borrow) {
                d[i] = (unsigned int)(cur + (unsigned long long)BASE - borrow);
                borrow = 1ull;
            } else {
                d[i] = (unsigned int)(cur - borrow);
                borrow = 0ull;
            }
        }
        trim();
    }

    /* exact division by a small positive q */
    void divSmall(unsigned int q) {
        unsigned long long rem = 0ull;
        for (size_t i = d.size(); i-- > 0u;) {
            unsigned long long cur = rem * (unsigned long long)BASE + (unsigned long long)d[i];
            d[i] = (unsigned int)(cur / (unsigned long long)q);
            rem = cur % (unsigned long long)q;
        }
        trim();
    }

    void print() const {
        printf("%u", d.back());
        for (size_t i = d.size() - 1u; i-- > 0u;) printf("%09u", d[i]);
        putchar('\n');
    }
};

/* f(n) = floor(2^(n+1)/3) computed exactly */
static void solveOne(int n) {
    Big x;
    unsigned long long e = (unsigned long long)n + 1ull;
    unsigned long long r = e % 30ull;
    unsigned long long q = e / 30ull;
    x.setSmall(1ull << r);            /* r <= 29, safe in 64 bits */
    for (unsigned long long i = 0ull; i < q; ++i) x.mul2pow30();
    x.subSmall((n & 1) ? 1u : 2u);    /* 2^(n+1) mod 3 is 1 or 2 */
    x.divSmall(3u);                   /* exact: remainder is 0 */
    x.print();
}

int main(void) {
    int m = 0;
    if (scanf("%d", &m) != 1) return 0;
    for (int i = 0; i < m; ++i) {
        int n = 0;
        if (scanf("%d", &n) != 1) return 0;
        solveOne(n);
    }
    return 0;
}
