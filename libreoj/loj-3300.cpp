#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll modpow(ll a, ll e, ll p) {
    a %= p; if (a < 0) a += p;
    ll r = 1 % p;
    while (e > 0) {
        if (e & 1) r = r * a % p;
        a = a * a % p;
        e >>= 1;
    }
    return r;
}

int main() {
    ll n, x, p;
    int m;
    scanf("%lld %lld %lld %d", &n, &x, &p, &m);
    vector<ll> a(m + 1);
    for (int i = 0; i <= m; i++) scanf("%lld", &a[i]);

    vector<vector<ll>> S(m + 1, vector<ll>(m + 1, 0));
    S[0][0] = 1 % p;
    for (int j = 1; j <= m; j++)
        for (int i = 1; i <= j; i++)
            S[j][i] = (S[j - 1][i - 1] + (ll)i * S[j - 1][i]) % p;

    vector<ll> b(m + 1, 0);
    for (int i = 0; i <= m; i++)
        for (int j = i; j <= m; j++)
            b[i] = (b[i] + a[j] % p * S[j][i]) % p;

    ll base = (1 + x % p) % p;
    ll fall = 1 % p, xp = 1 % p;
    ll ans = 0;
    for (int i = 0; i <= m; i++) {
        ll term = b[i] * fall % p;
        term = term * xp % p;
        term = term * modpow(base, n - i, p) % p;
        ans = (ans + term) % p;
        fall = fall * ((n - i) % p) % p;
        xp = xp * (x % p) % p;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(m^2 + m log n), Memory: O(m^2)
