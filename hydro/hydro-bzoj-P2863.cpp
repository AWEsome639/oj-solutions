#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
ll modpow(ll a, ll e) {
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    if (n == 0) { cout << 1 << "\n"; return 0; }
    vector<ll> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    auto C = [&](int a, int b) -> ll {
        if (b < 0 || b > a) return 0;
        return fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };
    int maxExp = n * n / 4 + 2;
    vector<int> pow2(maxExp + 1);
    pow2[0] = 1;
    for (int i = 1; i <= maxExp; i++) pow2[i] = (2LL * pow2[i - 1]) % MOD;
    vector<ll> f(n + 1, 0);
    f[0] = 1;
    for (int i = 1; i <= n; i++) {
        ll sum = 0;
        for (int k = 1; k <= i; k++) {
            ll term = C(i, k) * pow2[k * (i - k)] % MOD * f[i - k] % MOD;
            if (k & 1) { sum += term; if (sum >= MOD) sum -= MOD; }
            else { sum -= term; if (sum < 0) sum += MOD; }
        }
        f[i] = sum;
    }
    cout << f[n] % MOD << "\n";
    return 0;
}
