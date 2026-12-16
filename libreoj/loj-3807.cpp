#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

vector<ll> divisors(ll x) {
    vector<ll> d;
    if (x == 0) return d;
    for (ll i = 1; i * i <= x; ++i) {
        if (x % i == 0) {
            d.push_back(i);
            if (i != x / i) d.push_back(x / i);
        }
    }
    sort(d.begin(), d.end());
    return d;
}

ll gcdll(ll a, ll b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

template <ll M>
ll modpow(ll a, ll e) {
    ll r = 1 % M;
    a %= M;
    if (a < 0) a += M;
    while (e > 0) {
        if (e & 1) r = r * a % M;
        a = a * a % M;
        e >>= 1;
    }
    return r;
}

template <ll M>
bool eval_zero(const vector<ll>& b, ll num, ll invden) {
    ll x = ((num % M) + M) % M;
    x = x * invden % M;
    int n = (int)b.size() - 1;
    ll v = ((b[n] % M) + M) % M;
    for (int i = n - 1; i >= 0; --i) {
        v = (v * x + ((b[i] % M) + M) % M) % M;
    }
    return v == 0;
}

const ll M1 = 1000000007LL;
const ll M2 = 1000000009LL;
const ll M3 = 998244353LL;

struct Cand {
    ll num, den;
    int qi;
    bool operator<(const Cand& o) const {
        if (num != o.num) return num < o.num;
        return den < o.den;
    }
};

struct Frac { ll num, den; };

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> a(n + 1);
    for (int i = 0; i <= n; ++i) scanf("%lld", &a[i]);

    vector<Frac> roots;
    // Strip factors of x: coefficient a[0] is the constant term.
    int st = 0;
    bool hasZero = false;
    while (st <= n && a[st] == 0) {
        hasZero = true;
        ++st;
    }
    if (hasZero) roots.push_back({0, 1});
    if (st > n) {
        // Zero polynomial (not expected under constraints): only 0 reported.
        printf("%d\n", (int)roots.size());
        for (size_t i = 0; i < roots.size(); ++i) printf("%lld\n", roots[i].num);
        return 0;
    }
    vector<ll> b(a.begin() + st, a.end());
    int deg = (int)b.size() - 1;
    if (deg >= 1) {
        ll c0 = b[0], cn = b.back();
        if (c0 < 0) c0 = -c0;
        if (cn < 0) cn = -cn;
        vector<ll> P = divisors(c0);
        vector<ll> Q = divisors(cn);
        int nq = (int)Q.size();
        vector<ll> inv1(nq), inv2(nq), inv3(nq);
        for (int j = 0; j < nq; ++j) {
            inv1[j] = modpow<M1>(Q[j], M1 - 2);
            inv2[j] = modpow<M2>(Q[j], M2 - 2);
            inv3[j] = modpow<M3>(Q[j], M3 - 2);
        }
        vector<Cand> cand;
        cand.reserve(2 * P.size() * Q.size());
        for (size_t ip = 0; ip < P.size(); ++ip) {
            ll p = P[ip];
            for (int sgn = 0; sgn < 2; ++sgn) {
                ll pp = sgn == 0 ? p : -p;
                for (int jq = 0; jq < nq; ++jq) {
                    ll q = Q[jq];
                    ll g = gcdll(pp, q);
                    ll num = pp / g, den = q / g;
                    if (den < 0) { num = -num; den = -den; }
                    // Find index of den in Q via binary search.
                    int idx = (int)(lower_bound(Q.begin(), Q.end(), den) - Q.begin());
                    cand.push_back({num, den, idx});
                }
            }
        }
        sort(cand.begin(), cand.end());
        for (size_t i = 0; i < cand.size(); ++i) {
            if (i > 0 && cand[i].num == cand[i - 1].num && cand[i].den == cand[i - 1].den) continue;
            ll num = cand[i].num;
            int qi = cand[i].qi;
            if (eval_zero<M1>(b, num, inv1[qi]) &&
                eval_zero<M2>(b, num, inv2[qi]) &&
                eval_zero<M3>(b, num, inv3[qi])) {
                roots.push_back({num, cand[i].den});
            }
        }
    }

    sort(roots.begin(), roots.end(), [](const Frac& x, const Frac& y) {
        __int128 l = (__int128)x.num * y.den, r = (__int128)y.num * x.den;
        return l < r;
    });

    printf("%d\n", (int)roots.size());
    for (size_t i = 0; i < roots.size(); ++i) {
        if (roots[i].den == 1) printf("%lld\n", roots[i].num);
        else printf("%lld/%lld\n", roots[i].num, roots[i].den);
    }
    return 0;
}
