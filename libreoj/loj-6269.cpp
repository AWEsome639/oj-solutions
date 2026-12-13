#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;
const ll inv2 = 500000004;
const ll inv6 = 166666668;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> f(n + 1, 0), P(n + 1, 0), g(n + 1, 0), h(n + 1, 0);
    f[1] = 1;
    if (n >= 2) P[2] = 1;
    for (int t = 2; t <= n; t++) {
        int s = t - 1;
        g[s] = P[s];
        if (s % 2 == 0) g[s] = (g[s] + f[s / 2]) % MOD;
        g[s] = g[s] * inv2 % MOD;

        ll F3 = 0;
        for (int a = 1; a <= s - 1; a++) F3 = (F3 + f[a] * P[s - a]) % MOD;
        ll Q = 0;
        for (int a = 1; 2 * a < s; a++) Q = (Q + f[a] * f[s - 2 * a]) % MOD;
        ll R = (s % 3 == 0) ? f[s / 3] : 0;
        h[s] = (F3 + 3 * Q + 2 * R) % MOD * inv6 % MOD;

        f[t] = (f[t - 1] + g[s] + h[s]) % MOD;

        ll pt = 0;
        for (int a = 1; a < t; a++) pt = (pt + f[a] * f[t - a]) % MOD;
        P[t] = pt;
    }
    printf("%lld\n", f[n]);
    return 0;
}
// Time: O(n^2), Memory: O(n)
