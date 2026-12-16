#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdl(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1;
    ll g = exgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

ll modinv(ll a, ll m) {
    ll x, y;
    exgcd(a, m, x, y);
    return ((x % m) + m) % m;
}

int main() {
    freopen("dragon.in", "r", stdin);
    freopen("dragon.out", "w", stdout);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<ll> a(n), p(n), rew(n);
        for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
        for (int i = 0; i < n; i++) scanf("%lld", &p[i]);
        for (int i = 0; i < n; i++) scanf("%lld", &rew[i]);
        multiset<ll> swords;
        for (int i = 0; i < m; i++) { ll x; scanf("%lld", &x); swords.insert(x); }

        bool ok = true;
        ll R = 0, M = 1;
        ll low = 0;

        for (int i = 0; i < n && ok; i++) {
            auto it = swords.upper_bound(a[i]);
            if (it == swords.begin()) it = swords.begin();
            else --it;
            ll s = *it;
            swords.erase(it);
            swords.insert(rew[i]);

            ll g = gcdl(s, p[i]);
            if (a[i] % g != 0) { ok = false; break; }
            ll sp = s / g, pp = p[i] / g, ap = a[i] / g;
            ll r2, m2;
            if (pp == 1) { r2 = 0; m2 = 1; }
            else {
                ll inv = modinv(sp % pp, pp);
                r2 = (ll)((__int128)(ap % pp) * inv % pp);
                m2 = pp;
            }
            low = max(low, (a[i] + s - 1) / s);

            if (M == 1) { R = r2; M = m2; continue; }
            ll gg = gcdl(M, m2);
            ll diff = r2 - R;
            if (diff % gg != 0) { ok = false; break; }
            ll M1 = M / gg, M2 = m2 / gg;
            ll t = ((diff / gg) % M2 + M2) % M2;
            ll inv = modinv(M1 % M2, M2);
            ll k = (ll)((__int128)t * inv % M2);
            R = R + M * k;
            M = M1 * m2;
            R = ((R % M) + M) % M;
        }

        if (!ok) { printf("-1\n"); continue; }
        ll ans = R;
        if (ans < low) {
            ll k = (low - ans + M - 1) / M;
            ans += k * M;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O((n+m) log(n+m) + n log P), Memory: O(n+m)
