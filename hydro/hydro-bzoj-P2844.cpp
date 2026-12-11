// BZOJ 2844 albus: rank of the first occurrence of Q among all 2^n subset xors.
// Linear basis (RREF over GF(2)) + multiplicity 2^(n-r).
#include <cstdio>
#include <cstring>

static int bas[32];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    memset(bas, 0, sizeof(bas));
    int r = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        for (int b = 30; b >= 0; --b) {
            if (!((x >> b) & 1)) continue;
            if (bas[b]) {
                x ^= bas[b];
            } else {
                bas[b] = x;
                ++r;
                break;
            }
        }
    }
    // Reduce to RREF: every pivot bit belongs to exactly one basis vector.
    for (int b = 0; b <= 30; ++b) {
        if (!bas[b]) continue;
        for (int c = 30; c >= 0; --c) {
            if (c == b || !bas[c]) continue;
            if ((bas[c] >> b) & 1) bas[c] ^= bas[b];
        }
    }
    int q;
    if (scanf("%d", &q) != 1) return 0;
    // Membership test.
    int y = q;
    for (int b = 30; b >= 0; --b) {
        if ((y >> b) & 1) {
            if (!bas[b]) {
                printf("0\n");
                return 0;
            }
            y ^= bas[b];
        }
    }
    // Rank: number of distinct values strictly smaller than Q.
    long long k = 0, pw = 1;
    for (int b = 0; b <= 30; ++b) {
        if (!bas[b]) continue;
        if ((q >> b) & 1) k += pw;
        pw <<= 1;
    }
    // Every distinct value occurs 2^(n-r) times.
    long long mult = 1, base = 2, e = n - r;
    while (e > 0) {
        if (e & 1) mult = mult * base % 10086;
        base = base * base % 10086;
        e >>= 1;
    }
    long long ans = ((k % 10086) * mult + 1) % 10086;
    printf("%lld\n", ans);
    return 0;
}
