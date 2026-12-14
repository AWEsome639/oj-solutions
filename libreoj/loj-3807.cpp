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
    return d;
}

ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

const ll M1 = 1000000007;
const ll M2 = 1000000009;
const ll M3 = 998244353;

bool eval_zero(const vector<ll>& a, ll p, ll q, ll M) {
    int n = (int)a.size() - 1;
    vector<ll> pp(n + 1), qp(n + 1);
    pp[0] = 1 % M; qp[0] = 1 % M;
    for (int i = 1; i <= n; ++i) {
        pp[i] = pp[i - 1] * ((p % M + M) % M) % M;
        qp[i] = qp[i - 1] * ((q % M + M) % M) % M;
    }
    ll val = 0;
    for (int i = 0; i <= n; ++i) {
        ll term = ((a[i] % M) + M) % M;
        term = term * pp[i] % M;
        term = term * qp[n - i] % M;
        val = (val + term) % M;
    }
    return val == 0;
}

struct Frac { ll num, den; };

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> a(n + 1);
    for (int i = 0; i <= n; ++i) scanf("%lld", &a[i]);

    vector<Frac> roots;
    // root zero after stripping factors of x
    while (!a.empty() && a[0] == 0) {
        roots.push_back({0, 1});
        a.erase(a.begin());
    }
    if (a.empty()) {
        printf("0\n");
        return 0;
    }

    ll c0 = a[0], cn = a.back();
    vector<ll> P = divisors(llabs(c0));
    vector<ll> Q = divisors(llabs(cn));

    set<pair<ll,ll>> seen;
    for (ll p : P) {
        for (ll sgn = -1; sgn <= 1; sgn += 2) {
            ll pp = p * sgn;
            for (ll q : Q) {
                ll g = gcdll(llabs(pp), q);
                ll num = pp / g, den = q / g;
                if (den < 0) { num = -num; den = -den; }
                if (seen.count({num, den})) continue;
                if (eval_zero(a, num, den, M1) &&
                    eval_zero(a, num, den, M2) &&
                    eval_zero(a, num, den, M3)) {
                    seen.insert({num, den});
                    roots.push_back({num, den});
                }
            }
        }
    }

    sort(roots.begin(), roots.end(), [](const Frac& x, const Frac& y) {
        ll l = x.num * y.den, r = y.num * x.den;
        return l < r;
    });

    printf("%d\n", (int)roots.size());
    for (auto f : roots) {
        if (f.den == 1) printf("%lld\n", f.num);
        else printf("%lld/%lld\n", f.num, f.den);
    }
    return 0;
}
// Time: O(n * d(a0) * d(an) * 3), Memory: O(n + d(a0)d(an))
