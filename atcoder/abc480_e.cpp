#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef long long i64;

static u64 N;

// product of a, a+d, ..., a+(L-1)d  <= N ?
static inline bool ok(u64 a, u64 d, int L) {
    u64 p = 1;
    for (int i = 0; i < L; i++) {
        u64 x = a + (u64)i * d;
        if (p > N / x) return false;
        p *= x;
    }
    return true;
}

static u64 isqrt_u64(u64 v) {
    if (v == 0) return 0;
    u64 r = (u64)sqrtl((long double)v);
    while ((__int128)(r + 1) * (r + 1) <= (__int128)v) r++;
    while ((__int128)r * r > (__int128)v) r--;
    return r;
}

int main() {
    if (scanf("%llu", &N) != 1) return 0;
    long long ans = 0;
    for (int L = 3; ; L++) {
        if (!ok(1, 1, L)) break;            // minimal product is L! (a=1,d=1)
        // global d upper bound: max d with ok(1,d,L)
        u64 lo = 1, hi = 1;
        while (ok(1, hi, L)) { hi *= 2; if (hi > (u64)2e18) break; }
        // invariant: ok(1,lo)=true, ok(1,hi)=false (or huge)
        while (lo < hi) {
            u64 mid = lo + (hi - lo + 1) / 2;
            if (ok(1, mid, L)) lo = mid; else hi = mid - 1;
        }
        u64 dhi = lo;                        // max d with a=1
        // max a with d=1
        u64 alo = 1, ahi = 1;
        while (ok(ahi, 1, L)) { ahi *= 2; if (ahi > (u64)2e18) break; }
        while (alo < ahi) {
            u64 mid = alo + (ahi - alo + 1) / 2;
            if (ok(mid, 1, L)) alo = mid; else ahi = mid - 1;
        }
        u64 amax = alo;
        if (L == 3) {
            // a*(a+d)*(a+2d) <= N  <=>  2 d^2 + 3 a d + a^2 <= floor(N/a)
            for (u64 a = 1; a <= amax; a++) {
                u64 M = N / a;
                u64 s = isqrt_u64(a * a + 8 * M);
                u64 d = (s > 3 * a) ? (s - 3 * a) / 4 : 0;
                while (d > 0 && !ok(a, d, L)) d--;
                while (ok(a, d + 1, L)) d++;
                ans += (long long)d;
            }
        } else {
            for (u64 a = 1; a <= amax; a++) {
                u64 lo2 = 0, hi2 = dhi;
                if (!ok(a, 1, L)) continue;
                while (lo2 < hi2) {
                    u64 mid = lo2 + (hi2 - lo2 + 1) / 2;
                    if (ok(a, mid, L)) lo2 = mid; else hi2 = mid - 1;
                }
                ans += (long long)lo2;
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
