// LOJ 10166  "Number Game"  (Yiben Tong 5.3, exercise 1)  -- digit DP, queries
//
// Task.  Given queries (a, b, N) with 1 <= a <= b <= 2^31-1 and 1 <= N < 100,
// count x in [a, b] whose digit sum is divisible by N.
//
// ---------------------------------------------------------------------------
// 1) Prefix count.  Let
//        C(x) = #{ y : 0 <= y <= x,  ds(y) mod N == 0 }.
//    The predicate is the same on [a, b], so answer = C(b) - C(a-1).
//
// 2) Fixed-width padding.  Let L = number of decimal digits of x (L = 1 for
//    x = 0).  Map every y in [0, x] to its L-digit zero-padded string.  This
//    is a bijection onto the length-L digit strings that are lexicographically
//    <= the digit string of x, and padding does not change ds(y).  Therefore
//    the DP needs NO "have we started with a non-zero digit yet" state -- the
//    classic source of off-by-one errors here vanishes, because a leading zero
//    contributes 0 to the digit sum exactly like any other zero digit.
//
// 3) Free-suffix table.  free[p][s] = number of p-digit strings (leading zeros
//    allowed) whose digit sum is congruent to s modulo the current N.  Fixing
//    the first digit d splits off the remaining p-1 digits:
//        free[0][0] = 1,  free[0][s] = 0 for s != 0,
//        free[p][s] = sum_{d=0..9} free[p-1][(s - d) mod N].
//
// 4) Tight walk over the digits x[0..L-1].  Keep
//        rem_i = (x[0] + ... + x[i-1]) mod N      (rem_0 = 0).
//    At position i, for every digit v < x[i] the number built so far is
//    already strictly smaller than x, so all L-1-i trailing digits are free.
//    Its digit sum equals rem_i + v + (suffix sum), hence the number of good
//    completions is
//        free[L-1-i][ (N - (rem_i + v) mod N) mod N ].
//    After the last position, x itself is good iff rem_L == 0.
//
// Correctness.  Take any y < x and let i be the first index where y and x
// differ; then y[i] < x[i] and y[0..i-1] = x[0..i-1].  The pair (i, y[i]) is
// unique, so step 4 visits y exactly once, with exactly its fixed prefix and
// its free suffix; no y < x is missed or counted twice.  y = x is added
// separately.  Hence C(x) counts exactly { 0 <= y <= x : N | ds(y) }, and
// C(b) - C(a-1) answers the query.
//
// Complexity.  L <= 10 (b <= 2^31-1), N <= 99.  The table is precomputed once
// for every N: O(100 * 9 * 100 * 10) ~ 1e6 operations at startup, 100*10*100
// int64 cells = 800 KB.  Each query then costs O(L * 10) <= 90 operations.
// Integer only: no floating point, no division by N (N need not be prime, there
// is no modular inverse), no shift whose count could reach the type width.
// Every value fits: free[p][s] <= 10^p <= 10^11 and C(x) <= 2^31.
//
// Input format.  The statement says "each group is a, b, N" and shows a single
// sample line -- there is no leading test count, so triples are read until EOF.
// Compatibility net: a file that starts with a lone count T has 1 + 3T tokens,
// i.e. token_count % 3 == 1; data written to the statement always has a
// multiple of 3 tokens, so the "skip one leading token" branch is unreachable
// on conforming input.
//
// Verified (see work/easy/loj10166_verify.md): official sample; exhaustive
// brute force for every interval with b <= 60 and every N in 1..99; random
// deeper ranges against an independent "started-flag" digit DP; invariants for
// N = 1, 3, 9 at the maximum bound; end-point cases; ASan+UBSan at maximum
// bounds with many queries; mutation tests.

#include <cstdio>
#include <vector>

static int N;                                          // modulus of the current query

// freeCnt[n][p][s]: p-digit strings, digit sum == s (mod n).  n = 0 unused;
// p <= 9 because a suffix has at most L-1 <= 9 digits for b <= 2^31-1.
static long long freeCnt[100][10][100];

// Precompute the table for every legal N once, so a file with many queries
// stays fast even if consecutive queries use different moduli.
static void buildAll(void) {
    for (int n = 1; n < 100; ++n) {
        freeCnt[n][0][0] = 1;
        for (int p = 1; p <= 9; ++p)
            for (int s = 0; s < n; ++s) {
                long long sum = 0;
                for (int d = 0; d < 10; ++d) sum += freeCnt[n][p - 1][((s - d) % n + n) % n];
                freeCnt[n][p][s] = sum;
            }
    }
}

// C(x) for modulus N >= 1; returns 0 for x < 0 (so a = 0 stays harmless).
static long long countUpTo(long long x) {
    if (x < 0) return 0;
    int d[24], L = 0;
    long long t = x;
    do { d[L++] = (int)(t % 10); t /= 10; } while (t > 0);
    for (int i = 0, j = L - 1; i < j; ++i, --j) { int tmp = d[i]; d[i] = d[j]; d[j] = tmp; }

    long long ans = 0;
    int rem = 0;                                       // sum(prefix) mod N
    for (int i = 0; i < L; ++i) {
        int suffix = L - 1 - i;
        for (int v = 0; v < d[i]; ++v) {
            int need = (N - (rem + v) % N) % N;        // suffix sum needed mod N
            ans += freeCnt[N][suffix][need];
        }
        rem = (rem + d[i]) % N;
    }
    if (rem == 0) ++ans;                               // x itself
    return ans;
}

int main(void) {
    std::vector<long long> tok;
    long long v;
    while (std::scanf("%lld", &v) == 1) tok.push_back(v);
    if (tok.size() < 3) return 0;

    size_t pos = 0;
    if (tok.size() % 3 == 1) pos = 1;                  // leading count T (see header)

    buildAll();
    for (; pos + 3 <= tok.size(); pos += 3) {
        long long a = tok[pos], b = tok[pos + 1];
        N = (int)tok[pos + 2];
        std::printf("%lld\n", countUpTo(b) - countUpTo(a - 1));
    }
    return 0;
}
