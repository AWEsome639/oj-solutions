#include <bits/stdc++.h>
using namespace std;

// Fast modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) res = res * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return res;
}

// Main function
int main() {
    // Constants
    const int MOD = 100003;
    long long m, n;
    cin >> m >> n;

    // Total states: m^n
    long long total = mod_pow(m, n, MOD);
    // States with no adjacent same: m * (m-1)^{n-1}
    long long safe = m * mod_pow(m - 1, n - 1, MOD) % MOD;
    // States with at least one adjacent same: total - safe
    long long ans = (total - safe) % MOD;
    if (ans < 0) ans += MOD;
    cout << ans << endl;
    return 0;
}
