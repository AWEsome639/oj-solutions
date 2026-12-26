#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static ll P;

ll mulmod(ll a, ll b) {
    return (ll)((lll)a * b % P);
}

ll modpow(ll a, ll e) {
    ll r = 1 % P;
    a %= P;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

ll invmod(ll a) {
    return modpow(a, P - 2);
}

ll modpow_gen(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = (ll)((lll)r * a % m);
        a = (ll)((lll)a * a % m);
        e >>= 1;
    }
    return r;
}

// CRT: x = r1 mod m1, x = r2 mod m2, gcd(m1,m2)=1 ; m1*m2 <= 1e18
// here m1 is a power of 2, m2 = 3^k (k >= 1)
ll crt(ll r1, ll m1, ll r2, ll m2) {
    // inverse of m1 mod m2 via Euler: phi(3^k) = 2*3^(k-1)
    ll phi = 2 * (m2 / 3);
    ll invm = modpow_gen(m1 % m2, phi - 1, m2);
    ll diff = (r2 - r1) % m2;
    if (diff < 0) diff += m2;
    ll t = (ll)((lll)diff * invm % m2);
    return (ll)((lll)r1 + (lll)m1 * t);
}

// Solve g^x = h in subgroup of order q^e given g has order q^e, q in {2,3}
ll dlog_prime_power(ll g, ll h, int q, int e) {
    // powers q^i
    vector<ll> qpow(e + 1);
    qpow[0] = 1;
    for (int i = 1; i <= e; i++) qpow[i] = qpow[i - 1] * q;
    // gamma = g^(q^(e-1))
    ll gamma = modpow(g, qpow[e - 1] % (P - 1));
    vector<ll> table(q);
    table[0] = 1;
    for (int d = 1; d < q; d++) table[d] = mulmod(table[d - 1], gamma);
    ll x = 0;
    ll ginv = invmod(g);
    ll ginvx = 1; // g^{-x}
    for (int i = 0; i < e; i++) {
        // t = (h * g^{-x})^(q^(e-1-i))
        ll t = modpow(mulmod(h, ginvx), qpow[e - 1 - i] % (P - 1));
        int d = -1;
        for (int k = 0; k < q; k++) if (table[k] == t) { d = k; break; }
        if (d < 0) return -1; // should not happen
        x += (ll)d * qpow[i];
        if (d) ginvx = mulmod(ginvx, modpow(ginv, ((lll)qpow[i] * d) % (P - 1)));
    }
    return x;
}

int main() {
    ll b, n;
    if (scanf("%lld %lld %lld", &P, &b, &n) != 3) return 0;
    ll pm1 = P - 1;
    // p-1 = 2^a * 3^b
    int a = 0, bb = 0;
    ll tmp = pm1;
    while (tmp % 2 == 0) { tmp /= 2; a++; }
    while (tmp % 3 == 0) { tmp /= 3; bb++; }
    // order of b
    ll ord = pm1;
    int a2 = a, b2 = bb;
    while (a2 > 0 && modpow(b, ord / 2) == 1) { ord /= 2; a2--; }
    while (b2 > 0 && modpow(b, ord / 3) == 1) { ord /= 3; b2--; }
    // check n in subgroup
    if (modpow(n, ord) != 1) { printf("-1\n"); return 0; }
    ll mod2 = 1; for (int i = 0; i < a2; i++) mod2 *= 2;
    ll mod3 = 1; for (int i = 0; i < b2; i++) mod3 *= 3;
    ll r2 = 0, r3 = 0;
    if (a2 > 0) {
        ll g2 = modpow(b, ord / mod2);
        ll h2 = modpow(n, ord / mod2);
        r2 = dlog_prime_power(g2, h2, 2, a2);
        if (r2 < 0) { printf("-1\n"); return 0; }
    }
    if (b2 > 0) {
        ll g3 = modpow(b, ord / mod3);
        ll h3 = modpow(n, ord / mod3);
        r3 = dlog_prime_power(g3, h3, 3, b2);
        if (r3 < 0) { printf("-1\n"); return 0; }
    }
    ll ans;
    if (a2 > 0 && b2 > 0) ans = crt(r2, mod2, r3, mod3);
    else if (a2 > 0) ans = r2;
    else if (b2 > 0) ans = r3;
    else ans = 0;
    ans %= ord;
    printf("%lld\n", ans);
    return 0;
}
