#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long mod_pow(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

long long mod_inv(long long a) {
    return mod_pow(a, MOD - 2);
}

long long phi(long long n) {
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

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        long long ans = 0;
        for (long long d = 1; d * d <= n; ++d) {
            if (n % d == 0) {
                long long e1 = d;
                long long e2 = n / d;
                // term for e1
                long long term1 = phi(e1) % MOD * mod_pow(n, n / e1) % MOD;
                ans = (ans + term1) % MOD;
                if (e1 != e2) {
                    long long term2 = phi(e2) % MOD * mod_pow(n, n / e2) % MOD;
                    ans = (ans + term2) % MOD;
                }
            }
        }
        ans = ans * mod_inv(n) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
