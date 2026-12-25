#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

// Fast exponentiation: computes (base^exp) % MOD
long long modpow(long long base, long long exp, int mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

int main() {
    // Read input
    int N;
    scanf("%d", &N);

    // Total sequences: 10^N
    long long total = modpow(10, N, MOD);

    // Sequences with no 0: 9^N
    long long no0 = modpow(9, N, MOD);

    // Sequences with no 9: 9^N
    long long no9 = no0;

    // Sequences with no 0 and no 9: 8^N
    long long no0no9 = modpow(8, N, MOD);

    // Inclusion-Exclusion Principle
    // Answer = total - (no0 + no9) + no0no9
    long long ans = (total - no0 - no9 + no0no9) % MOD;
    if (ans < 0) ans += MOD;

    printf("%lld\n", ans);
    return 0;
}
