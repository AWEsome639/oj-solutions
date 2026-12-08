#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
typedef __int128 lll;
struct ModPart { ll p, q; vector<ll> f; };
static vector<ModPart> parts;
static ll M_;
static ll pwmod(ll b, ll e, ll m) {
    ll r = 1 % m; b %= m;
    while (e > 0) { if (e & 1) r = (ll)((lll)r * b % m); b = (ll)((lll)b * b % m); e >>= 1; }
    return r;
}
static ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (!b) { x = 1; y = 0; return a; }
    ll d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
static ll invMod(ll a, ll m) {
    ll x, y;
    exgcd(((a % m) + m) % m, m, x, y);
    return ((x % m) + m) % m;
}
static ll powmod128(ll b, lll e, ll m) {
    ll r = 1 % m; b %= m;
    while (e > 0) { if ((e & 1) != 0) r = (ll)((lll)r * b % m); b = (ll)((lll)b * b % m); e >>= 1; }
    return r;
}
static ll calc(const ModPart& P, ll n) {
    if (n == 0) return 1 % P.q;
    ll prod = 1 % P.q;
    lll E = 0;
    ll cur = n;
    while (cur > 0) {
        E += (lll)(cur / P.q);
        prod = (ll)((lll)prod * P.f[cur % P.q] % P.q);
        cur /= P.p;
    }
    ll base = P.f[P.q];
    if (base != 1 && E > 0) prod = (ll)((lll)prod * powmod128(base, E, P.q) % P.q);
    return prod;
}
static ll gcount(ll n, ll p) { ll s = 0; while (n) { n /= p; s += n; } return s; }
static ll CmodP(const ModPart& P, ll n, ll m) {
    ll e = gcount(n, P.p) - gcount(m, P.p) - gcount(n - m, P.p);
    if (e >= 62) return 0;
    ll pn = pwmod(P.p, e, P.q);
    if (pn == 0) return 0;
    ll a = calc(P, n), b = calc(P, m), c = calc(P, n - m);
    ll r = (ll)((lll)a * invMod(b, P.q) % P.q);
    r = (ll)((lll)r * invMod(c, P.q) % P.q);
    r = (ll)((lll)r * pn % P.q);
    return r % P.q;
}
int main() {
    int T;
    if (scanf("%d %lld", &T, &M_) != 2) return 0;
    ll tmp = M_;
    for (ll p = 2; p * p <= tmp; ++p) {
        if (tmp % p) continue;
        ll q = 1;
        while (tmp % p == 0) { tmp /= p; q *= p; }
        ModPart P; P.p = p; P.q = q;
        P.f.assign(q + 1, 1);
        for (ll i = 1; i <= q; ++i)
            P.f[i] = (i % p) ? (ll)((lll)P.f[i - 1] * i % q) : P.f[i - 1];
        parts.push_back(P);
    }
    if (tmp > 1) {
        ll p = tmp, q = tmp;
        ModPart P; P.p = p; P.q = q;
        P.f.assign(q + 1, 1);
        for (ll i = 1; i <= q; ++i)
            P.f[i] = (i % p) ? (ll)((lll)P.f[i - 1] * i % q) : P.f[i - 1];
        parts.push_back(P);
    }
    for (int t = 0; t < T; ++t) {
        ll n, m;
        scanf("%lld %lld", &n, &m);
        if (m < 0 || m > n) { printf("0\n"); continue; }
        ll ans = 0;
        for (size_t i = 0; i < parts.size(); ++i) {
            const ModPart& P = parts[i];
            ll r = CmodP(P, n, m);
            ll Mi = M_ / P.q;
            ll term = (ll)((lll)r * Mi % M_);
            term = (ll)((lll)term * invMod(Mi % P.q, P.q) % M_);
            ans = (ans + term) % M_;
        }
        printf("%lld\n", ans % M_);
    }
    return 0;
}
