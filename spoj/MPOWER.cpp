#include <bits/stdc++.h>
using namespace std;

// Compute (a * b) % mod safely for 64-bit a, b, mod <= 2^30
uint64_t mulmod(uint64_t a, uint64_t b, uint64_t mod) {
    // Use unsigned __int128 if available
#if defined(__SIZEOF_INT128__)
    return (uint64_t)((__uint128_t)a * b % mod);
#else
    // Fallback: use 64-bit arithmetic, safe for mod <= 2^30
    return (a * b) % mod;
#endif
}

// Compute (base^exp) % mod, where exp is small (0..9)
uint64_t powmod(uint64_t base, int exp, uint64_t mod) {
    uint64_t res = 1 % mod;
    for (int i = 0; i < exp; ++i)
        res = mulmod(res, base, mod);
    return res;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        uint64_t x, n;
        char ystr[10005];
        scanf("%llu %s %llu", &x, ystr, &n);

        // Precompute powx[d] = x^d % n for d=0..9
        uint64_t powx[10];
        powx[0] = 1 % n;
        for (int d = 1; d < 10; ++d)
            powx[d] = mulmod(powx[d - 1], x, n);

        uint64_t res = 1 % n;
        for (int i = 0; ystr[i]; ++i) {
            // res = res^10 % n
            // Compute res2 = res^2 % n, res4 = res^4 % n, res8 = res^8 % n
            uint64_t res2 = mulmod(res, res, n);
            uint64_t res4 = mulmod(res2, res2, n);
            uint64_t res8 = mulmod(res4, res4, n);
            res = mulmod(res8, res2, n); // res^10 = res^8 * res^2

            int d = ystr[i] - '0';
            res = mulmod(res, powx[d], n);
        }
        printf("%llu\n", res);
    }
    return 0;
}
