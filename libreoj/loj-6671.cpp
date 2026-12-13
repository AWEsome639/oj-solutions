#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
int main() {
    long long n, p;
    scanf("%lld %lld", &n, &p);
    int lim = (int)min(n, p);
    int mx = (int)max(n, p);
    vector<long long> fact(mx + 1), invfact(mx + 1);
    fact[0] = 1;
    for (int i = 1; i <= mx; i++) fact[i] = fact[i - 1] * i % MOD;
    auto power = [&](long long a, long long e) -> long long {
        long long r = 1;
        while (e) {
            if (e & 1) r = r * a % MOD;
            a = a * a % MOD;
            e >>= 1;
        }
        return r;
    };
    invfact[mx] = power(fact[mx], MOD - 2);
    for (int i = mx; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int a, int b) -> long long {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };
    long long ans = 0, pow2 = 1;
    for (int k = 0; k <= lim; k++) {
        long long term = pow2 * C((int)n, k) % MOD * C((int)p, k) % MOD;
        ans = (ans + term) % MOD;
        pow2 = pow2 * 2 % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(max(n,p)), Memory: O(max(n,p))
