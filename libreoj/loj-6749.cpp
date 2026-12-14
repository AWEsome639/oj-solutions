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
    int n, k;
    scanf("%d%d", &n, &k);
    int full = (1 << n) - 1;
    vector<vector<ll>> p(n, vector<ll>(n, 0));
    for (int e = 0; e < n * (n - 1); e++) {
        int x, y; ll pp, qq;
        scanf("%d%d%lld%lld", &x, &y, &pp, &qq);
        x--; y--;
        p[x][y] = pp * modpow(qq, MOD - 2) % MOD;
    }

    vector<ll> g(1 << n, 0);
    g[1] = 1;
    for (int step = 0; step < k; step++) {
        vector<ll> ng(1 << n, 0);
        for (int S = 1; S <= full; S++) {
            if (!g[S]) continue;
            // stay[j] = prod_{i in S} (1-p[i][j]); join[j] = 1-stay[j]
            vector<ll> stay(n, 1);
            for (int i = 0; i < n; i++) if (S >> i & 1) {
                for (int j = 0; j < n; j++) if (!(S >> j & 1)) {
                    stay[j] = stay[j] * ((1 - p[i][j] + MOD) % MOD) % MOD;
                }
            }
            // enumerate supersets T of S
            int outside = full ^ S;
            for (int U = outside; ; U = (U - 1) & outside) {
                ll prob = 1;
                for (int j = 0; j < n; j++) {
                    if (S >> j & 1) continue;
                    if (U >> j & 1) prob = prob * ((1 - stay[j] + MOD) % MOD) % MOD;
                    else prob = prob * stay[j] % MOD;
                }
                ng[S | U] = (ng[S | U] + g[S] * prob) % MOD;
                if (U == 0) break;
            }
        }
        g.swap(ng);
    }
    printf("%lld\n", g[full]);
    return 0;
}
// Time: O(k * 3^n * n), Memory: O(2^n)
