#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static ll pw(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = r * a % m;
        a = a * a % m;
        e >>= 1;
    }
    return r;
}

static ll gcdll(ll a, ll b) {
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

static ll exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}

/* gcd(a,m)==1, m>=1 ; returns inv in [0,m) */
static ll modinv(ll a, ll m) {
    if (m == 1) return 0;
    a %= m; if (a < 0) a += m;
    ll x, y;
    exgcd(a, m, x, y);
    x %= m; if (x < 0) x += m;
    return x;
}

int main() {
    ll p, k, a;
    if (scanf("%lld %lld %lld", &p, &k, &a) != 3) return 0;

    /* x^k = 0 (mod p), p prime  =>  x = 0 is the unique root */
    if (a == 0) { printf("1\n0\n"); return 0; }

    /* p = 2 : only nonzero residue is 1 ; x = 1 is the unique root */
    if (p == 2) { printf("1\n1\n"); return 0; }

    ll n = p - 1;                      /* order of the multiplicative group */

    /* ---- factor n ---- */
    vector<ll> qs;
    ll t = n;
    for (ll d = 2; d * d <= t; ++d) {
        if (t % d == 0) {
            qs.push_back(d);
            while (t % d == 0) t /= d;
        }
    }
    if (t > 1) qs.push_back(t);

    /* ---- primitive root g ---- */
    ll g = 2;
    for (;; ++g) {
        bool ok = true;
        for (size_t i = 0; i < qs.size(); ++i) {
            if (pw(g, n / qs[i], p) == 1) { ok = false; break; }
        }
        if (ok) break;
    }

    /* ---- B = log_g(a) in [0,n) by baby-step giant-step ---- */
    ll B = 0;
    {
        ll m = (ll)sqrt((double)n);
        while (m * m < n) ++m;
        if (m < 1) m = 1;
        unordered_map<ll, ll> tab;
        tab.reserve((size_t)m * 2 + 8);
        ll cur = a % p;                    /* a * g^j */
        for (ll j = 0; j < m; ++j) {
            if (tab.find(cur) == tab.end()) tab[cur] = j;
            cur = cur * g % p;
        }
        ll step = pw(g, m, p);                 /* g^m */
        ll giant = 1;                          /* g^{i*m} */
        for (ll i = 0; i <= m; ++i) {
            unordered_map<ll, ll>::iterator it = tab.find(giant);
            if (it != tab.end()) {
                ll cand = (i * m - it->second) % n;
                if (cand < 0) cand += n;
                B = cand;
                break;
            }
            giant = giant * step % p;
        }
    }

    /* k*t = B (mod n) has gcd(k,n) solutions iff gcd(k,n) | B */
    ll d = gcdll(k, n);
    if (B % d != 0) { printf("0\n"); return 0; }

    ll np = n / d, kp = k / d, Bp = B / d;
    ll t0 = (Bp % np) * modinv(kp % np, np) % np;

    /* x_i = g^{t0 + i*np} = x0 * (g^{np})^i */
    vector<ll> res((size_t)d);
    ll x = pw(g, t0, p);
    ll ratio = pw(g, np, p);
    for (ll i = 0; i < d; ++i) {
        res[(size_t)i] = x;
        x = x * ratio % p;
    }
    sort(res.begin(), res.end());

    printf("%lld\n", d);
    for (ll i = 0; i < d; ++i) printf("%lld\n", res[(size_t)i]);
    return 0;
}
