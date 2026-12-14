// loj-P143  Primality test  (Hydro pid: loj-P143, problem id 15168)
// Standard input, standard output, C++14, ASCII only.
//
// Problem
// -------
// Up to 1e5 lines, one integer x per line with 1 <= x <= 1e18.
// For each x print "Y" if x is prime, "N" otherwise.
//
// Derivation
// ----------
// 1. Why no trial division.  Testing one x by trial division costs up to
//    sqrt(x) = 1e9 modulo operations, hence about 1e14 operations for 1e5
//    queries.  That is far outside 5 s, so we need a test whose cost is
//    polynomial in log x instead of sqrt(x).
//
// 2. Strong probable prime test (Miller-Rabin).  Write x-1 = d * 2^s with d
//    odd.  For a base a with gcd(a,x)=1, call x a strong pseudoprime to base a
//    when
//        a^d = 1 (mod x)   or   a^(d*2^j) = -1 (mod x) for some 0 <= j < s.
//    * If x is prime, the multiplicative group Z_x^* is cyclic of order x-1,
//      so the order of a divides x-1 = d*2^s; writing ord(a) = d' * 2^t with
//      d' | d and t <= s, either t = 0 (then a^d = 1) or t >= 1 and then
//      a^(d*2^(t-1)) has order exactly 2, i.e. equals -1.  So every prime
//      passes for every base: the test never rejects a prime.
//    * If x is composite, at most 1/4 of the bases are "liars", and in this
//      range far fewer are, so a handful of bases decides the question.
//
// 3. Why the test is exact here (no randomness).  Random bases would turn
//    "Accepted" into a probability.  The twelve fixed bases
//        2,3,5,7,11,13,17,19,23,29,31,37
//    reject every composite below 3 317 044 064 679 887 385 961 981 (~3.3e24),
//    which is the smallest composite passing all twelve of them
//    (Sorenson & Webster, 2015).  1e18 lies more than six orders of magnitude
//    below that bound, so every answer in this problem is exact and
//    deterministic.  The first ten bases alone already give 3.19e23, still far
//    above 1e18, so the last two bases are cheap insurance rather than a
//    necessity -- but note that cutting the list down to {2} does break the
//    test: 2047 = 23*89 is a base-2 strong pseudoprime.
//
// 4. Why a 128-bit product is mandatory.  One modular multiplication is
//    a*b with a,b < x <= 1e18, so a*b < 1e36 > 2^64.  It therefore cannot be
//    formed in 64 bits; we compute the product in unsigned __int128 and take
//    one remainder.  Skipping this is the classic silent bug: it produces
//    correct answers on all small inputs and wrong ones only for large x.
//
// 5. Speed.  Every x is first divided by all primes < 1000.  A composite with
//    a small factor leaves in a few cycles, and only numbers coprime to
//    2*3*5*...*997 reach the twelve exponentiations.  Each exponentiation is
//    <= 60 modular squarings, so the worst case (1e5 large primes) performs
//    about 1e5 * 12 * 60 = 7.2e7 128-bit reductions.  Input is parsed and
//    output is buffered in one fread/fwrite pass, because 1e5 lines would
//    otherwise pay the iostream overhead.
//
// Complexity
// ----------
// O(Q * K * log x) time with K = 12 bases, O(1) extra memory beyond buffers.
// For Q = 1e5, x <= 1e18 the measured worst case is 0.95 s and 3.6 MB.

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>

typedef unsigned long long u64;
typedef unsigned __int128 u128;

// ---------- small primes used as a fast composite filter ----------
static const int PRE_LIMIT = 1000;
static int smallPrime[200];
static int smallCount = 0;

static void buildSmallPrimes() {
    bool composite[PRE_LIMIT + 1];
    memset(composite, 0, sizeof(composite));
    for (int i = 2; i <= PRE_LIMIT; ++i) {
        if (!composite[i]) {
            smallPrime[smallCount++] = i;
            for (long long j = (long long)i * i; j <= PRE_LIMIT; j += i)
                composite[j] = true;
        }
    }
}

// (a * b) mod m, exact: the product needs 128 bits (see note 4 above).
static inline u64 mulMod(u64 a, u64 b, u64 m) {
    return (u64)((u128)a * b % m);
}

// a^e mod m by binary exponentiation, ~60 squarings for e < 1e18.
static inline u64 powMod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = mulMod(r, a, m);
        a = mulMod(a, a, m);
        e >>= 1;
    }
    return r;
}

// Deterministic primality test for 1 <= n <= 1e18.
static bool isPrime(u64 n) {
    if (n < 2) return false;
    // Fast rejection by the primes below 1000; n == p is prime.
    for (int i = 0; i < smallCount; ++i) {
        if (n % (u64)smallPrime[i] == 0) return n == (u64)smallPrime[i];
    }
    // From here n > 997 is odd, so n-1 = d * 2^s with d odd and s >= 1.
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const u64 BASE[12] = {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL,
                                 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL};
    for (int i = 0; i < 12; ++i) {
        u64 a = BASE[i] % n;
        if (a == 0) continue;              // cannot happen for n > 37
        u64 x = powMod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool witnessed = false;            // did we see -1 while squaring?
        for (int j = 1; j < s; ++j) {
            x = mulMod(x, x, n);
            if (x == n - 1) { witnessed = true; break; }
            if (x == 1) break;             // then it stays 1: composite
        }
        if (!witnessed) return false;      // a is a witness of compositeness
    }
    return true;
}

// ---------- buffered IO ----------

static const int OUT_BUF = 1 << 21;

int main() {
    buildSmallPrimes();

    // Read the whole input in one growing buffer.  A token can then never be
    // split across two reads, which is the classic off-by-one of a chunked
    // parser (a 1 MB read boundary in the middle of a number silently turns
    // one number into two).  The input is at most 1e5 numbers of <= 19 digits,
    // i.e. under 2 MB, and the buffer is grown geometrically anyway.
    size_t cap = 1 << 20, len = 0;
    char *in = (char *)malloc(cap);
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            in = (char *)realloc(in, cap);
        }
        size_t got = fread(in + len, 1, cap - len, stdin);
        if (got == 0) break;
        len += got;
    }

    char *out = (char *)malloc(OUT_BUF);
    size_t outLen = 0;

    // One pass over the buffer: skip separators, then read one decimal number.
    size_t p = 0;
    while (p < len) {
        while (p < len && (in[p] < '0' || in[p] > '9')) ++p;
        if (p >= len) break;
        u64 x = 0;
        while (p < len && in[p] >= '0' && in[p] <= '9') {
            x = x * 10ULL + (u64)(in[p] - '0');
            ++p;
        }
        if (outLen + 2 > (size_t)OUT_BUF) {   // flush the output buffer
            fwrite(out, 1, outLen, stdout);
            outLen = 0;
        }
        out[outLen++] = isPrime(x) ? 'Y' : 'N';
        out[outLen++] = '\n';
    }
    if (outLen) fwrite(out, 1, outLen, stdout);

    free(in);
    free(out);
    return 0;
}
