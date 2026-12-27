#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

// Fast exponentiation: computes (base^exp) % mod
long long powmod(long long base, long long exp, int mod) {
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        long long p2 = powmod(2, n, MOD);
        long long sub = (1 + n) % MOD;
        long long n2 = n % MOD;
        long long n1 = (n - 1 + MOD) % MOD;
        long long c2 = n2 * n1 % MOD * ((MOD + 1) / 2) % MOD; // n*(n-1)/2 mod MOD
        sub = (sub + c2) % MOD;
        long long ans = (p2 - sub + MOD) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
