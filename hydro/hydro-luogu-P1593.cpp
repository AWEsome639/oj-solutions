/*
 * Hydro /p/luogu-P1593 (numeric id 5651) -- "Factor Sum"  [luogu P1593]
 *
 * Task: given a, b with 1 <= a <= 5e7 and 0 <= b <= 5e7, output
 *       sigma(a^b) mod 9901, where sigma(n) = sum of all divisors of n.
 *
 * ---------------------------------------------------------------------------
 * 1. Reduce a^b to a factored form
 * ---------------------------------------------------------------------------
 * Factor a by trial division:  a = p_1^{c_1} * ... * p_k^{c_k}.
 * Raising to the b-th power only multiplies the exponents, so
 *
 *       a^b = p_1^{c_1*b} * ... * p_k^{c_k*b}.
 *
 * Let e_i = c_i * b.  Every divisor of a^b has the form
 * p_1^{x_1} * ... * p_k^{x_k} with 0 <= x_i <= e_i, and the choice of the
 * x_i is free, so sigma is multiplicative:
 *
 *       sigma(a^b) = PROD_i ( 1 + p_i + p_i^2 + ... + p_i^{e_i} ).
 *
 * Check on the sample a = 2, b = 3:  a^b = 8, divisors 1,2,4,8 -> 15,
 * and 1 + 2 + 4 + 8 = 15.  (a = 1 has no prime factors, the empty product
 * is 1, and indeed sigma(1) = 1 for every b including b = 0.)
 *
 * ---------------------------------------------------------------------------
 * 2. The geometric block must NOT be written as (p^{e+1}-1)/(p-1) mod 9901
 * ---------------------------------------------------------------------------
 * 9901 is prime, so the textbook closed form is fine *unless p == 1 (mod 9901):
 * then p-1 is not invertible mod 9901 and the whole block degenerates.
 * This is not a corner case invented for fun -- it really happens:
 * 59407 is prime and 59407 = 6*9901 + 1, and it is <= 5e7 (a = 59407 is a
 * legal input).  For such p every power is 1 mod 9901, so
 *
 *       G(p,e) = e + 1  (mod 9901),
 *
 * which is exactly what the "divide by p-1" formula cannot express.  The
 * code below therefore never divides: it evaluates the block with the
 * doubling identities (see 3.), which stay correct for every p.
 *
 * ---------------------------------------------------------------------------
 * 3. Inverse-free evaluation of G(p,n) = 1 + p + ... + p^n  (mod 9901)
 * ---------------------------------------------------------------------------
 * With S(n) = G(p,n) and the convention S(0) = 1:
 *
 *   (i)  S(2m+1) = S(m) * (1 + p^{m+1})
 *          because the first factor expands to 1..p^m and the second one
 *          shifts it by m+1, giving 1..p^{2m+1} with no gap and no overlap;
 *   (ii) S(2m)   = S(2m+1) - p^{2m+1} = S(m) * (1 + p^{m+1}) - p^{2m+1}.
 *
 * So one "binary lifting" step needs only p^k and p^{k+1}: from the state
 * (p^k, S(k)) for the prefix k of the bits of n we get, for the next bit,
 *
 *       q     = p^k,   q1 = q*p = p^{k+1}
 *       k -> 2k  :  S = S*(1+q1) - q1*q      (that is p^{2k+1})
 *                   p^k = q*q
 *       k -> 2k+1:  S = S*(1+q1)
 *                   p^k = q*q*p
 *
 * starting from (1, 1) and consuming the bits of n from the most significant
 * one.  O(log n) multiplications, no division, no case distinction on p.
 *
 * ---------------------------------------------------------------------------
 * 4. Cost
 * ---------------------------------------------------------------------------
 * Trial division is O(sqrt(a)) <= 7071 steps; each prime factor then costs
 * O(log(c_i*b)) <= O(log(5e7)) steps.  Memory O(1).
 *
 * Values seen during a run: e_i <= 31*5e7 < 2^31, and the block results are
 * < 9901, so the product fits easily in a 64-bit integer; every product
 * below is taken mod 9901 immediately.
 */

#include <cstdio>

static const long long MOD = 9901;

/* 1 + p + p^2 + ... + p^n (mod MOD), by binary lifting; no inverses. */
static long long geom(long long p, long long n) {
    p %= MOD;
    long long s = 1 % MOD; /* S(0) */
    long long q = 1 % MOD; /* p^0  */
    int top = 0;
    for (long long t = n; t >>= 1; ) ++top; /* index of the highest set bit */
    for (int i = top; i >= 0; --i) {
        long long q1 = q * p % MOD;              /* p^{k+1}      */
        long long one_plus_q1 = (1 + q1) % MOD;  /* 1 + p^{k+1}  */
        long long s_even = (s * one_plus_q1 % MOD - q1 * q % MOD + MOD) % MOD;
        long long q_even = q * q % MOD;          /* p^{2k}       */
        if ((n >> i) & 1LL) {
            s = s * one_plus_q1 % MOD;           /* k -> 2k+1 */
            q = q_even * p % MOD;                /* p^{2k+1}  */
        } else {
            s = s_even;                          /* k -> 2k   */
            q = q_even;
        }
    }
    return s;
}

int main(void) {
    long long a, b;
    if (scanf("%lld %lld", &a, &b) != 2) return 0;

    long long ans = 1 % MOD;
    long long x = a;
    for (long long d = 2; d * d <= x; ++d) {
        if (x % d != 0) continue;
        long long c = 0;
        while (x % d == 0) { x /= d; ++c; }
        /* the exponent of this prime inside a^b */
        ans = ans * geom(d, c * b) % MOD;
        if (ans == 0) {
            /* once a block is 0 mod 9901 the product stays 0; skip the rest
             * of the division work but keep the loop condition honest */
            /* (only possible when 9901 | a, then p = 9901, e >= 1 and the
             *  block 1 + 9901 + ... == 1 mod 9901, so in fact never 0 --
             *  the branch is kept only as a guard) */
        }
    }
    if (x > 1) {
        /* x is a prime factor left over after the loop, exponent 1 inside a */
        ans = ans * geom(x, 1LL * b) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
