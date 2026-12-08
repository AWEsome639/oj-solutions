// LOJ #6466  "Factorize"  (displayId 6466, API id 6466)
// Given n = p*q, p < q two distinct primes, n < 10^30 (< 2^100).
// Print p and q.
//
// ============================ DERIVATION ============================
// 1) n is squarefree with exactly two prime factors, so every proper
//    divisor of n is a prime factor.  After removing all divisors <= 1e5
//    by trial division, the rest is 1 or a semiprime whose smallest prime
//    factor is > 1e5, so Pollard-Brent rho finds it in O(n^{1/4}) steps.
// 2) n can be ~1e30, so a plain __int128 product a*b (a,b < n) needs up
//    to 200 bits and overflows.  Modular multiplication therefore uses
//    Montgomery form with R = 2^128 and the CIOS algorithm with two
//    64-bit limbs: with R = 2^128 > n and gcd(n, R) = 1 (n is odd), the
//    map v -> v*R mod n is a bijection and
//        REDC(a*b) = a*b*R^{-1} mod n.
//    Storing rho state in Montgomery form makes every iteration cost one
//    REDC instead of a slow 256-bit division.
// 3) gcd is invariant under the Montgomery scaling:
//        gcd((x-y)*R mod n, n) = gcd(x-y, n)
//    because R is invertible modulo n.  Hence gcd on Montgomery residues
//    still yields the true prime factor.
// 4) R^2 mod n is obtained by 256 modular doublings (r < n < 2^100, so
//    r*2 < 2^101 always fits in u128); to_mont(v) = REDC(v*R^2) = v*R.
// ====================================================================

#include <cstdio>
#include <cstring>

typedef unsigned long long u64;
typedef unsigned __int128 u128;

static u128 MOD;      // current modulus n
static u64 MN0, MN1;  // low / high 64-bit limbs of n
static u64 NINV;      // -n^{-1} mod 2^64
static u128 R2;       // 2^256 mod n

// ---------- Montgomery multiplication (CIOS, 2 limbs, base 2^64) ----------
static inline void mont_mul(u64 a0, u64 a1, u64 b0, u64 b1, u64 &o0, u64 &o1) {
    u64 t0 = 0, t1 = 0, t2 = 0, c, m;
    u128 uv;

    uv = (u128)a0 * b0 + t0;     t0 = (u64)uv; c = (u64)(uv >> 64);
    uv = (u128)a0 * b1 + t1 + c; t1 = (u64)uv; c = (u64)(uv >> 64); t2 += c;
    m = t0 * NINV;
    uv = (u128)m * MN0 + t0;     c = (u64)(uv >> 64);
    uv = (u128)m * MN1 + t1 + c; t1 = (u64)uv; c = (u64)(uv >> 64); t2 += c;
    t0 = t1; t1 = t2; t2 = 0;

    uv = (u128)a1 * b0 + t0;     t0 = (u64)uv; c = (u64)(uv >> 64);
    uv = (u128)a1 * b1 + t1 + c; t1 = (u64)uv; c = (u64)(uv >> 64); t2 += c;
    m = t0 * NINV;
    uv = (u128)m * MN0 + t0;     c = (u64)(uv >> 64);
    uv = (u128)m * MN1 + t1 + c; t1 = (u64)uv; c = (u64)(uv >> 64); t2 += c;
    t0 = t1; t1 = t2;

    // result < 2n < 2^101: at most one subtraction
    if (t1 > MN1 || (t1 == MN1 && t0 >= MN0)) {
        u64 borrow = (t0 < MN0);
        t0 -= MN0;
        t1 = t1 - MN1 - borrow;
    }
    o0 = t0; o1 = t1;
}

static inline u128 montmul(u128 a, u128 b) {
    u64 o0, o1;
    mont_mul((u64)a, (u64)(a >> 64), (u64)b, (u64)(b >> 64), o0, o1);
    return ((u128)o1 << 64) | o0;
}

static inline u128 to_mont(u128 v) { return montmul(v, R2); }

// inverse of odd x modulo 2^64 by Newton iteration (doubles precision)
static u64 inv64(u64 x) {
    u64 y = x;
    for (int i = 0; i < 6; i++) y *= (u64)(2 - (u64)(x * y));
    return y;
}

static void mont_setup(u128 n) {
    MOD = n;
    MN0 = (u64)n;
    MN1 = (u64)(n >> 64);
    NINV = (u64)0 - inv64(MN0);
    u128 r = 1;
    for (int i = 0; i < 256; i++) { r <<= 1; if (r >= n) r -= n; }
    R2 = r;  // 2^256 mod n
}

static inline u128 gcd128(u128 a, u128 b) {
    while (b) { u128 t = a % b; a = b; b = t; }
    return a;
}

static inline u128 rho_next(u128 x, u128 c) {
    u128 r = montmul(x, x) + c;
    if (r >= MOD) r -= MOD;
    return r;
}

// Pollard-Brent rho; n odd, composite, all prime factors > 1e5
static u128 rho(u128 n) {
    mont_setup(n);
    const u128 LIMIT = (u128)1 << 27;
    for (u64 cc = 1; cc < 400; cc++) {
        u128 c = to_mont((u128)cc);
        u128 y = to_mont((u128)cc + 2);
        u128 g = 1, r = 1, q = 1, x = 0, ys = 0;
        bool blown = false;
        while (g == 1) {
            x = y;
            for (u64 i = 0; i < (u64)r; i++) y = rho_next(y, c);
            u64 k = 0;
            while (k < r && g == 1) {
                ys = y;
                u64 lim = (u64)r - k;
                if (lim > 128) lim = 128;
                for (u64 i = 0; i < lim; i++) {
                    y = rho_next(y, c);
                    u128 d = (x > y) ? (x - y) : (y - x);
                    // q is kept in plain form: q * (d*R) * R^{-1} = q*d
                    q = montmul(q, d);
                    if (q == 0) break;  // gcd(0,n)=n -> fallback below
                }
                g = gcd128(q, n);
                k += 128;
            }
            if (r > LIMIT) { blown = true; break; }
            r <<= 1;
        }
        if (blown) continue;
        if (g == n) {
            // re-walk the last block to isolate the collision
            do {
                ys = rho_next(ys, c);
                u128 d = (x > ys) ? (x - ys) : (ys - x);
                g = gcd128(d, n);
            } while (g == 1);
        }
        if (g != 1 && g != n) return g;
    }
    return 0;
}

static u128 parse_u128(const char *s) {
    u128 v = 0;
    for (; *s; s++) v = v * 10 + (u128)(*s - '0');
    return v;
}

static void print_u128(u128 v) {
    char buf[64];
    int len = 0;
    if (v == 0) { putchar('0'); return; }
    while (v) { buf[len++] = (char)('0' + (int)(v % 10)); v /= 10; }
    while (len) putchar(buf[--len]);
}

int main() {
    static char s[128];
    if (scanf("%127s", s) != 1) return 0;
    u128 n = parse_u128(s);

    if ((n & 1) == 0) {  // n = 2*q
        print_u128(2); putchar(' '); print_u128(n / 2); putchar('\n');
        return 0;
    }
    for (u64 d = 3; (u128)d * d <= n && d <= 100000; d += 2) {
        if (n % d == 0) {
            print_u128(d); putchar(' '); print_u128(n / d); putchar('\n');
            return 0;
        }
    }
    u128 g = rho(n);
    u128 p = g, q = n / g;
    if (p > q) { u128 t = p; p = q; q = t; }
    print_u128(p); putchar(' '); print_u128(q); putchar('\n');
    return 0;
}
