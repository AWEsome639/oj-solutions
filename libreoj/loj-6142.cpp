#include <cstdio>

typedef unsigned long long u64;
typedef long long i64;
static const int P = 1000003;

static int fact[P], invfact[P];

static i64 power(i64 a, i64 e) {
    i64 r = 1;
    while (e) {
        if (e & 1) r = r * a % P;
        a = a * a % P;
        e >>= 1;
    }
    return r;
}

static i64 comb_small(int n, int k) {
    if (k < 0 || k > n) return 0;
    return (i64)fact[n] * invfact[k] % P * invfact[n - k] % P;
}

static i64 comb_lucas(u64 n, u64 k) {
    i64 r = 1;
    while (n || k) {
        int a = (int)(n % P), b = (int)(k % P);
        if (b > a) return 0;
        r = r * comb_small(a, b) % P;
        n /= P; k /= P;
    }
    return r;
}

int main() {
    u64 n;
    scanf("%llu", &n);
    fact[0] = 1;
    for (int i = 1; i < P; ++i) fact[i] = (i64)fact[i - 1] * i % P;
    invfact[P - 1] = (int)power(fact[P - 1], P - 2);
    for (int i = P - 1; i > 0; --i) invfact[i - 1] = (i64)invfact[i] * i % P;

    i64 all = comb_lucas(2 * n, n);
    i64 alt = 0;
    if (!(n & 1)) {
        alt = comb_lucas(n, n / 2);
        if (((n / 2) & 1)) alt = (P - alt) % P;
    }
    i64 ans = (all + alt) % P;
    ans = ans * ((P + 1) / 2) % P;
    printf("%lld\n", ans);
    return 0;
}
