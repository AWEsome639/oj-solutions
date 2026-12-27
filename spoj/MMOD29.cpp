#include <bits/stdc++.h>
using namespace std;

long long modpow(long long a, long long b, long long mod) {
    long long res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X;
    const long long MOD = 29;
    const long long inv2 = 15;
    const long long inv21 = 18;
    while (cin >> X && X) {
        long long term1 = (modpow(2, 2 * X + 1, MOD) - 1 + MOD) % MOD;
        long long term2 = (modpow(3, X + 1, MOD) - 1 + MOD) % MOD;
        long long term3 = (modpow(167, X + 1, MOD) - 1 + MOD) % MOD;
        long long ans = term1;
        ans = (ans * term2) % MOD;
        ans = (ans * inv2) % MOD;
        ans = (ans * term3) % MOD;
        ans = (ans * inv21) % MOD;
        cout << ans << "\n";
    }
    return 0;
}
