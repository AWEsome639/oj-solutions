#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXN = 2000000;

// Precompute factorials and modular inverses
vector<long long> fact(MAXN + 1), inv_fact(MAXN + 1);

// Fast modular exponentiation
long long mod_exp(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

// Precompute factorials and modular inverses
void precompute_factorials() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    inv_fact[MAXN] = mod_exp(fact[MAXN], MOD - 2, MOD);
    for (int i = MAXN - 1; i >= 0; --i) {
        inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % MOD;
    }
}

// Compute nCr % MOD
long long nCr(int n, int r) {
    if (r > n || r < 0) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precompute_factorials();

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        // Using the identity: sum_{r=1}^n r * C(n,r)^2 = n * C(2n-1, n-1)
        long long result = n * nCr(2 * n - 1, n - 1) % MOD;
        cout << result << '\n';
    }

    return 0;
}
