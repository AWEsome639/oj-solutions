#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

// Function to compute modular inverse using Fermat's Little Theorem
int modInverse(int a, int mod) {
    int res = 1, power = mod - 2;
    while (power) {
        if (power & 1) res = 1LL * res * a % mod;
        a = 1LL * a * a % mod;
        power >>= 1;
    }
    return res;
}

int main() {
    int n, m;
    cin >> n >> m;

    // Precompute factorials and modular inverses
    vector<int> fact(n + 1, 1), invFact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = 1LL * fact[i - 1] * i % MOD;
    }
    invFact[n] = modInverse(fact[n], MOD);
    for (int i = n - 1; i >= 1; --i) {
        invFact[i] = 1LL * invFact[i + 1] * (i + 1) % MOD;
    }

    // Compute C(n, m) = fact[n] * invFact[m] * invFact[n - m] % MOD
    int result = 1LL * fact[n] * invFact[m] % MOD * invFact[n - m] % MOD;
    cout << result << endl;

    return 0;
}
