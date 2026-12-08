// LOJ 10197 - "Prime Distance" (Yi Ben Tong 6.2 Example 1; source Waterloo
// local / POJ 2689).
//
// Task: for each [L, R] (1 <= L < R < 2^31, R - L <= 1e6), among all pairs of
// adjacent primes inside [L, R], report the pair with the smallest gap and the
// pair with the largest gap.  Ties: report the pair that appears first.
//
// Algorithm: segmented sieve.
//   1) Once, sieve all primes up to 46340 = floor(sqrt(2^31 - 1)).
//   2) For one query, create isPrime[0 .. R-L]; isPrime[x-L] = 1 means "x is
//      still a candidate prime".  For every small prime p with p*p <= R mark
//      all multiples of p in [L, R] that are >= max(p*p, ceil(L/p)*p).
//   3) Scan [L, R] in increasing order; every unmarked x is prime.  Between two
//      consecutive primes update best (min gap) and worst (max gap); because the
//      scan is increasing and updates are strict, ties keep the earliest pair.
//
// Correctness proof.
//   Lemma 1. Every composite n >= 2 has a prime divisor p <= sqrt(n).
//     Proof: let p be the smallest prime divisor of n; n = p*q with q >= p,
//     hence n >= p*p, i.e. p <= sqrt(n).
//   Lemma 2. After step 2, x in [L, R] is unmarked iff x is prime.
//     (=>) If x is composite, take its smallest prime divisor p.  By Lemma 1,
//     p <= sqrt(x) <= sqrt(R), so p is in the small-prime table.  Also x = p*q
//     with q >= p, hence x >= p*p, and x is a multiple of p inside [L, R]; the
//     marking loop starts at max(p*p, ceil(L/p)*p) <= x and steps by p, so x is
//     marked.  Contradiction.
//     (<=) If x is prime then no loop marks it: a loop with p marks only
//     multiples of p that are >= p*p, and a prime x has no divisor p < x;
//     for p = x we would need x >= x*x, i.e. x <= 1, impossible.  Also 1 is
//     excluded by clamping L to at least 2 (0 and 1 are not prime).
//   Lemma 3. The reported pairs are correct.
//     The scan lists all primes of [L, R] in increasing order.  Adjacent primes
//     in this list are exactly the adjacent primes of the interval, so the
//     strict comparisons compute the true minimum and maximum gap.  For an
//     equal gap, later pairs are rejected by the strict comparison, so the
//     first pair wins, as required.
//   Combining the lemmas gives the answer for every query.
//
// Why starting at p*p is safe: multiples p*k with k < p were already marked by
// a smaller prime factor of k, and starting at p*p avoids crossing out p itself,
// which is prime.
//
// Complexity.  Pre-sieve O(sqrt(MAXR) * log log sqrt(MAXR)).  One query:
//   O(pi(sqrt(R)) + (R-L+1) * sum_{p <= sqrt(R)} 1/p + (R-L+1))
//   = O(sqrt(R) + (R-L+1) * log log R) time, O(R-L+1) memory.
//   With R-L+1 <= 1e6 and sqrt(R) <= 46340 this is about 2.6e6 marking steps.
//
// Overflow / portability notes.
//   * L, R, start and loop variables are long long: (L + p - 1) can exceed
//     2^31 - 1 (e.g. L = 2^31 - 2, p = 46340), so 32-bit int would overflow.
//     p*p fits in long long (46340^2 = 2147395600).
//   * The small-prime table is sized 5000 > pi(46340) = 4792.
//   * No floating point, no modular inverse, no variable-count bit shifts.
//   * This file is pure ASCII; only <cstdio>, <cstddef>, <vector> are used.
//
// Edge cases covered by construction:
//   * L = 1: 1 is never reported as prime (clamped), e.g. [1,2] has only 2.
//   * intervals with 0 or 1 prime: "There are no adjacent primes."
//   * R = 2^31 - 1: sqrt(R) < 46341, the table is large enough.
//   * perfect-square composite R (e.g. 49): marked by p = sqrt(R) because the
//     break condition is p*p > R (not >=).

#include <cstdio>
#include <cstddef>
#include <vector>

static const int SIEVE_LIMIT = 46340;  // floor(sqrt(2^31 - 1))
static const int MAX_SMALL_PRIMES = 5000;

static int smallPrime[MAX_SMALL_PRIMES];
static int smallPrimeCount = 0;

static void buildSmallPrimes() {
    std::vector<char> composite(SIEVE_LIMIT + 1, 0);
    for (int i = 2; i <= SIEVE_LIMIT; ++i) {
        if (!composite[i]) {
            smallPrime[smallPrimeCount++] = i;
            for (long long j = 1LL * i * i; j <= SIEVE_LIMIT; j += i) {
                composite[(std::size_t)j] = 1;
            }
        }
    }
}

int main() {
    buildSmallPrimes();

    long long L = 0, R = 0;
    std::vector<char> isPrime;  // isPrime[x - L] == 1 iff x is a candidate
    while (std::scanf("%lld %lld", &L, &R) == 2) {
        if (L < 2) L = 2;  // 1 is not prime

        long long length = R - L + 1;
        if (length <= 0) {
            std::puts("There are no adjacent primes.");
            continue;
        }
        isPrime.assign((std::size_t)length, 1);

        for (int i = 0; i < smallPrimeCount; ++i) {
            long long p = smallPrime[i];
            if (p * p > R) break;
            long long start = p * p;
            long long k = (L + p - 1) / p;  // ceil(L / p)
            if (k * p > start) start = k * p;
            for (long long x = start; x <= R; x += p) {
                isPrime[(std::size_t)(x - L)] = 0;
            }
        }

        long long previous = -1;
        long long closeA = -1, closeB = -1;
        long long farA = -1, farB = -1;
        long long bestGap = -1, worstGap = -1;
        for (long long x = L; x <= R; ++x) {
            if (!isPrime[(std::size_t)(x - L)]) continue;
            if (previous >= 0) {
                long long gap = x - previous;
                if (bestGap < 0 || gap < bestGap) {
                    bestGap = gap;
                    closeA = previous;
                    closeB = x;
                }
                if (worstGap < 0 || gap > worstGap) {
                    worstGap = gap;
                    farA = previous;
                    farB = x;
                }
            }
            previous = x;
        }

        if (bestGap < 0) {
            std::puts("There are no adjacent primes.");
        } else {
            std::printf("%lld,%lld are closest, %lld,%lld are most distant.\n",
                        closeA, closeB, farA, farB);
        }
    }
    return 0;
}
