// CKEWLK - Cake Walk
// F(1)=M; F(N)=sum_{i=1}^{N-1} F(i). Hence for N>=2, F(N)=2^(N-2)*M.
// C(N)=M+N+F(N), reduced mod MOD, then factorized; the cake price is the
// largest prime factor (special factor) of C(N). Total = sum of prices.
#include <cstdio>

const long long MOD = 1000000007LL;

static long long modpow(long long base, long long e, long long mod) {
    long long r = 1 % mod;
    base %= mod;
    while (e > 0) {
        if (e & 1) r = r * base % mod;
        base = base * base % mod;
        e >>= 1;
    }
    return r;
}

// Largest prime factor of x (x <= MOD). 0 when x <= 1.
static long long largest_prime_factor(long long x) {
    if (x <= 1) return 0;
    long long best = 1;
    for (long long p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            best = p;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) best = x;
    return best;
}

int main() {
    int T;
    long long M;
    if (scanf("%d %lld", &T, &M) != 2) return 0;

    long long total = 0;
    for (int t = 0; t < T; ++t) {
        long long N;
        if (scanf("%lld", &N) != 1) return 0;

        long long F;
        if (N == 1) {
            F = M % MOD;
        } else {
            F = (M % MOD) * modpow(2, N - 2, MOD) % MOD;
        }
        long long C = (M % MOD + N % MOD + F) % MOD;
        total += largest_prime_factor(C);
    }

    printf("The President needs to pay %lld dollar(s)\n", total);
    return 0;
}
