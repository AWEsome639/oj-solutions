#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 10000007LL;

long long mod_pow(long long base, long long exp) {
    base %= MOD;
    long long result = 1 % MOD;
    while (exp > 0) {
        if (exp & 1LL) {
            result = result * base % MOD;
        }
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k;

    while (cin >> n >> k) {
        if (n == 0 && k == 0) {
            break;
        }

        // Z_n = S_n + P_n, so
        // Z_n + Z_{n-1} - 2Z_{n-2}
        // = n^k + 2(n-1)^k + n^n + 2(n-1)^(n-1).
        long long nm = n % MOD;
        long long pm = (n - 1) % MOD;

        long long ans = 0;
        ans = (ans + mod_pow(nm, k)) % MOD;
        ans = (ans + 2LL * mod_pow(pm, k)) % MOD;
        ans = (ans + mod_pow(nm, n)) % MOD;
        ans = (ans + 2LL * mod_pow(pm, n - 1)) % MOD;

        cout << ans << '\n';
    }

    return 0;
}
