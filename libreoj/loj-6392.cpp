#include <cstdio>

typedef unsigned long long u64;
typedef __int128 i128;

static u64 N;

static u64 mulmod(u64 a, u64 b) {
    return (u64)((i128)a * (i128)b % (i128)N);
}

static u64 powmod(u64 base, u64 exp) {
    u64 r = 1 % N;
    base %= N;
    while (exp) {
        if (exp & 1ULL) r = mulmod(r, base);
        base = mulmod(base, base);
        exp >>= 1;
    }
    return r;
}

/* Extended Euclid: returns gcd(p,q) and sets a*p + b*q = gcd */
static u64 exgcd(u64 p, u64 q, i128 &a, i128 &b) {
    if (q == 0) { a = 1; b = 0; return p; }
    i128 na, nb;
    u64 g = exgcd(q, p % q, na, nb);
    a = nb;
    b = na - (i128)(p / q) * nb;
    return g;
}

/* v is coprime to N, so its inverse exists */
static u64 invmod(u64 v) {
    i128 a, b;
    exgcd((u64)(v % N), (u64)N, a, b);
    a %= (i128)N;
    if (a < 0) a += (i128)N;
    return (u64)a;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        u64 c1, c2, e1, e2;
        scanf("%llu %llu %llu %llu %llu", &c1, &c2, &e1, &e2, &N);
        i128 a, b;
        exgcd(e1, e2, a, b);            /* a*e1 + b*e2 = 1 */
        u64 m = 1 % N;
        if (a >= 0) m = mulmod(m, powmod(c1 % N, (u64)a));
        else        m = mulmod(m, powmod(invmod(c1 % N), (u64)(-a)));
        if (b >= 0) m = mulmod(m, powmod(c2 % N, (u64)b));
        else        m = mulmod(m, powmod(invmod(c2 % N), (u64)(-b)));
        printf("%llu\n", m);
    }
    return 0;
}
