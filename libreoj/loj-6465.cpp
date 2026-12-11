#include <cstdio>
#include <cmath>
typedef unsigned long long u64;
typedef __int128 i128;
static inline u64 mulmod(u64 a, u64 b, u64 m) { return (u64)((i128)a * b % m); }
static u64 pw(u64 a, u64 e, u64 m) {
    u64 r = 1 % m; a %= m;
    while (e) { if (e & 1) r = mulmod(r, a, m); a = mulmod(a, a, m); e >>= 1; }
    return r;
}
static u64 isq(u64 x) {
    if (!x) return 0;
    u64 r = (u64)sqrtl((long double)x);
    while ((i128)(r + 1) * (r + 1) <= (i128)x) ++r;
    while ((i128)r * r > (i128)x) --r;
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        u64 x;
        scanf("%llu", &x);
        if (x == 1) { puts("0 1"); continue; }
        if (x == 2) { puts("1 1"); continue; }
        if (x % 4 != 1) { puts("QAQ"); continue; }
        u64 g = 2;
        while (pw(g, (x - 1) / 2, x) != x - 1) ++g;
        u64 root = pw(g, (x - 1) / 4, x);
        u64 ra = 0, rb = 0;
        bool ok = false;
        for (int att = 0; att < 2 && !ok; att++) {
            u64 r0 = att == 0 ? root : x - root;
            u64 a = x, b = r0;
            while ((i128)b * b > (i128)x) { u64 t = a % b; a = b; b = t; }
            u64 rem = x - b * b;
            u64 rt = isq(rem);
            if (rt * rt == rem) { ra = b; rb = rt; ok = true; }
        }
        if (!ok) { puts("QAQ"); continue; }
        if (ra > rb) { u64 t = ra; ra = rb; rb = t; }
        printf("%llu %llu\n", ra, rb);
    }
    return 0;
}
