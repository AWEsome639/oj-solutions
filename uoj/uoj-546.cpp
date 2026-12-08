#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstring>
#include <vector>
#include <map>
#include <utility>
#include <algorithm>

typedef long long ll;

static const ll MOD = 998244353;

static ll modpow(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    b %= mod;
    while (e > 0) {
        if (e & 1) r = (ll)((__int128)r * b % mod);
        b = (ll)((__int128)b * b % mod);
        e >>= 1;
    }
    return r;
}

static ll gcd_ll(ll x, ll y) { while (y) { ll t = x % y; x = y; y = t; } return x; }

int n;
ll p, phi;
std::vector<ll> a;

int main() {
    if (scanf("%d %lld", &n, &p) != 2) return 0;
    a.resize(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);

    /* factor p, compute phi(p) */
    phi = p;
    {
        ll x = p;
        for (ll d = 2; d * d <= x; d++) {
            if (x % d == 0) {
                phi = phi / d * (d - 1);
                while (x % d == 0) x /= d;
            }
            if (d > 100000) break;
        }
        if (x > 1) phi = phi / x * (x - 1);
    }

    /* prime factors of phi */
    std::vector<ll> pf;
    {
        ll x = phi;
        for (ll d = 2; d * d <= x; d++) {
            if (x % d == 0) { pf.push_back(d); while (x % d == 0) x /= d; }
            if (d > 100000) break;
        }
        if (x > 1) pf.push_back(x);
    }

    std::vector<ll> pw2(n + 1);
    pw2[0] = 1;
    for (int i = 1; i <= n; i++) pw2[i] = pw2[i - 1] * 2 % MOD;

    ll ans = 0;

    /* units: class identified by d = phi / ord(a); C(b) covers units x with d_b | d_x */
    std::map<ll, int> cnt;              /* d -> count */
    std::vector<ll> nonunits;
    for (int i = 0; i < n; i++) {
        if (gcd_ll(a[i], p) != 1) { nonunits.push_back(a[i]); continue; }
        ll ord = phi;
        for (size_t j = 0; j < pf.size(); j++) {
            ll r = pf[j];
            while (ord % r == 0 && modpow(a[i], ord / r, p) == 1) ord /= r;
        }
        cnt[phi / ord]++;
    }

    std::vector<std::pair<ll, int> > cls(cnt.begin(), cnt.end());
    int k = (int)cls.size();
    for (int i = 0; i < k; i++) {
        ll d = cls[i].first;
        int s = cls[i].second;
        int f = 0;
        for (int j = 0; j < k; j++)
            if (j != i && d % cls[j].first == 0) f += cls[j].second;
        ll ways = (pw2[s] - 1 + MOD) % MOD;
        ans = (ans + ways * pw2[n - s - f]) % MOD;
    }

    /* non-units (only when p = q^k): each element is its own class,
       powers die out; f[a] = #elements b != a with a in C(b) */
    if (!nonunits.empty()) {
        std::map<ll, int> inList;
        for (int i = 0; i < n; i++) inList[a[i]] = 1;
        std::map<ll, int> fcnt;
        for (int i = 0; i < n; i++) fcnt[a[i]] = 0;
        for (size_t i = 0; i < nonunits.size(); i++) {
            ll cur = nonunits[i];
            for (int step = 0; step < 64; step++) {
                cur = (ll)((__int128)cur * nonunits[i] % p);
                if (cur == 0) break;
                if (inList.count(cur)) fcnt[cur]++;
            }
        }
        for (size_t i = 0; i < nonunits.size(); i++) {
            int f = fcnt[nonunits[i]];
            ans = (ans + pw2[n - 1 - f]) % MOD;
        }
    }

    printf("%lld\n", ans % MOD);
    return 0;
}
