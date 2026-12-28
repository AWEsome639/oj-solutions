#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000003;

long long modpow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

long long euler_phi(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            result -= result / p;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c;
    while (c--) {
        long long a, b;
        cin >> a >> b;
        long long L = a + b;
        if (L == 0) {
            cout << 0 << "\n";
            continue;
        }
        long long g = __gcd(a, b); // std::gcd is C++17, but __gcd is GCC; we can implement own gcd
        // Actually we can use std::gcd in C++17, but problem says C++14, so implement own gcd
        // Let's implement own gcd function
        // But we already used __gcd above; let's replace with own function
        // We'll define a lambda or function
        // For simplicity, we'll use a custom gcd function
        // But we already wrote __gcd; let's fix
        // We'll define a function gcd_ll
        // Let's rewrite
        // Actually we can use std::gcd in C++17, but problem says C++14, so implement own gcd
        // Let's define a function
        // We'll do it below
        // For now, we'll use a custom gcd
        // Let's define a lambda
        // But we already used __gcd; let's replace
        // We'll define a function
        // Let's do it properly
        // We'll define a function gcd_ll
        // But we are in main, so we can define a lambda
        // Let's do:
        auto gcd_ll = [](long long x, long long y) {
            while (y) { long long t = x % y; x = y; y = t; }
            return x;
        };
        g = gcd_ll(a, b);
        long long M = L / g;
        // compute divisors of M
        vector<long long> divisors;
        for (long long i = 1; i * i <= M; ++i) {
            if (M % i == 0) {
                divisors.push_back(i);
                if (i != M / i) divisors.push_back(M / i);
            }
        }
        sort(divisors.begin(), divisors.end());
        long long cycles = 0;
        for (long long d : divisors) {
            long long phi_val = euler_phi(M / d);
            long long term = modpow(2, g * d, MOD);
            cycles = (cycles + phi_val % MOD * term) % MOD;
        }
        cycles = cycles * modpow(M, MOD - 2, MOD) % MOD;
        long long total = modpow(2, L, MOD);
        long long ans = (total - cycles + MOD) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
