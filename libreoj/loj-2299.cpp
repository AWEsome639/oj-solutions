#include <bits/stdc++.h>
using namespace std;

const int MOD = 10000;

long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;

    long long m = 1;          // m modulo MOD
    long long even = 1;       // sum over squarefree odd divisors with even #primes, phi
    long long odd = 0;        // odd #primes

    for (int i = 0; i < k; i++) {
        int p;
        long long e;
        scanf("%d %lld", &p, &e);
        m = m * modpow(p, e) % MOD;
        if (p != 2) {
            long long q = (p - 1) % MOD;
            long long ne = (even + odd * q) % MOD;
            long long no = (odd + even * q) % MOD;
            even = ne;
            odd = no;
        }
    }

    long long politician = (even - 1 + MOD) % MOD; // remove divisor 1
    long long soldier = odd % MOD;
    long long total = (m - 1 + MOD) % MOD;         // sum phi(d) over d|m, d>1
    long long scholar = (total - politician - soldier) % MOD;
    scholar = (scholar + MOD) % MOD;

    printf("%lld\n%lld\n%lld\n", politician, soldier, scholar);
    return 0;
}
