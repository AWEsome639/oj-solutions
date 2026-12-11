#include <cstdio>
using namespace std;
typedef unsigned long long ull;
typedef __int128 lll;

static const ull MOD = 7528443412579576937ULL;

static ull mulmod(ull a, ull b) {
    return (ull)((lll)a * b % MOD);
}

int main() {
    ull b, d, n;
    if (scanf("%llu %llu %llu", &b, &d, &n) != 3) return 0;
    if (n == 0) { printf("1\n"); return 0; }
    ull c = (d - b * b) / 4;
    // matrix M = [[b, c], [1, 0]], state (S_k, S_{k-1})
    ull m00 = b % MOD, m01 = c % MOD, m10 = 1, m11 = 0;
    ull r00 = 1, r01 = 0, r10 = 0, r11 = 1;
    ull e = n - 1;
    while (e > 0) {
        if (e & 1ULL) {
            ull a00 = (mulmod(r00, m00) + mulmod(r01, m10)) % MOD;
            ull a01 = (mulmod(r00, m01) + mulmod(r01, m11)) % MOD;
            ull a10 = (mulmod(r10, m00) + mulmod(r11, m10)) % MOD;
            ull a11 = (mulmod(r10, m01) + mulmod(r11, m11)) % MOD;
            r00 = a00; r01 = a01; r10 = a10; r11 = a11;
        }
        ull b00 = (mulmod(m00, m00) + mulmod(m01, m10)) % MOD;
        ull b01 = (mulmod(m00, m01) + mulmod(m01, m11)) % MOD;
        ull b10 = (mulmod(m10, m00) + mulmod(m11, m10)) % MOD;
        ull b11 = (mulmod(m10, m01) + mulmod(m11, m11)) % MOD;
        m00 = b00; m01 = b01; m10 = b10; m11 = b11;
        e >>= 1;
    }
    // (S_n, S_{n-1}) = M^n * (b, 2)
    ull sn = (mulmod(r00, b % MOD) + mulmod(r01, 2)) % MOD;
    if ((n % 2 == 0) && c > 0) {
        if (sn == 0) sn = MOD;
        sn -= 1;
    }
    printf("%llu\n", sn);
    return 0;
}
