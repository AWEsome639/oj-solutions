// TAHSINREC - Scary Secret Diary
// f(n,k) - f(n-1,k) = f(n-1,k-1), f(n,0)=1, f(n,k)=0 for n<k  =>  f(N,K) = C(N,K)
// Compute C(N,K) mod M exactly via prime-exponent vector of the binomial:
//   C(N,K) = prod p^{e_p},  e_p = v_p(N!) - v_p(K!) - v_p((N-K)!)
// No factorisation of M needed, so composite M up to 1e12 is fine.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;

static const int LIM = 100000;
static bool isComp[LIM + 1];
static vector<int> primes;

static void sieve() {
    isComp[0] = isComp[1] = true;
    for (int i = 2; i <= LIM; ++i) {
        if (!isComp[i]) {
            primes.push_back(i);
            if ((long long)i * i <= LIM)
                for (long long j = (long long)i * i; j <= LIM; j += i) isComp[(int)j] = true;
        }
    }
}

static inline ull mulmod(ull a, ull b, ull m) { return (ull)((u128)a * b % m); }

// exponent of prime p in n!
static inline int legendre(int n, int p) {
    int s = 0;
    while (n) { n /= p; s += n; }
    return s;
}

int main() {
    sieve();
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long N, K;
        ull M;
        if (scanf("%lld %lld %llu", &N, &K, &M) != 3) return 0;
        if (M == 1 || K < 0 || K > N || N <= 0) { puts("0"); continue; }
        int n = (int)N, k = (int)K;
        ull ans = 1 % M;
        for (size_t i = 0; i < primes.size() && primes[i] <= n; ++i) {
            int p = primes[i];
            int e = legendre(n, p) - legendre(k, p) - legendre(n - k, p);
            ull pp = (ull)p;
            while (e-- > 0) ans = mulmod(ans, pp, M);
        }
        printf("%llu\n", ans % M);
    }
    return 0;
}
