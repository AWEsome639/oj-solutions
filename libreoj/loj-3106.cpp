#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    int p[4];
    if (scanf("%d %d %d %d %d", &n, &p[0], &p[1], &p[2], &p[3]) != 5) return 0;

    vector<ll> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;

    int kmax = min(p[0], min(p[1], min(p[2], p[3])));
    ll ans = 0;

    for (int k = 0; k <= kmax; k++) {
        int m = n - 4 * k;
        if (m < 0) break;
        int q[4];
        for (int i = 0; i < 4; i++) q[i] = p[i] - k;

        // f[s] = coefficient of t^s in product of truncated exponentials.
        vector<ll> f(m + 1, 0);
        f[0] = 1;
        for (int i = 0; i < 4; i++) {
            vector<ll> g(m + 1, 0);
            for (int s = 0; s <= m; s++) {
                ll sum = 0;
                int up = min(q[i], s);
                for (int y = 0; y <= up; y++) {
                    sum += f[s - y] * invfact[y] % MOD;
                }
                g[s] = sum % MOD;
            }
            f.swap(g);
        }

        ll ways = fact[n - 3 * k] * invfact[k] % MOD;
        ways = ways * f[m] % MOD;
        if (k & 1) ans = (ans - ways + MOD) % MOD;
        else ans = (ans + ways) % MOD;
    }

    printf("%lld\n", ans);
    return 0;
}
