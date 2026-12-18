#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll LIM = 1000000000LL;

ll gcdll(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

ll modpow(ll a, ll e, ll mod) {
    if (mod == 1) return 0;
    ll res = 1 % mod;
    a %= mod;
    if (a < 0) a += mod;
    while (e > 0) {
        if (e & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return res;
}

ll inv_mod(ll a, ll mod) {
    if (mod == 1) return 0;
    ll b = mod, u = 1, v = 0;
    while (b) {
        ll t = a / b;
        a -= t * b; swap(a, b);
        u -= t * v; swap(u, v);
    }
    u %= mod;
    if (u < 0) u += mod;
    return u;
}

vector<pair<ll, int> > factorize(ll x) {
    vector<pair<ll, int> > res;
    if (x % 2 == 0) {
        int c = 0;
        while (x % 2 == 0) {
            x /= 2;
            ++c;
        }
        res.push_back(make_pair(2LL, c));
    }
    for (ll p = 3; p * p <= x; p += 2) {
        if (x % p == 0) {
            int c = 0;
            while (x % p == 0) {
                x /= p;
                ++c;
            }
            res.push_back(make_pair(p, c));
        }
    }
    if (x > 1) res.push_back(make_pair(x, 1));
    return res;
}

ll multiplicative_order(ll k, ll q, ll phi) {
    ll d = phi;
    vector<pair<ll, int> > fac = factorize(phi);
    for (size_t i = 0; i < fac.size(); ++i) {
        ll p = fac[i].first;
        while (d % p == 0 && modpow(k, d / p, q) == 1) d /= p;
    }
    return d;
}

ll discrete_log(ll k, ll r, ll q, ll d) {
    r %= q;
    if (d == 1) return (r == 1 % q) ? 0 : -1;

    ll m = 1;
    while (m * m < d) ++m;

    unordered_map<ll, ll> baby;
    baby.reserve((size_t)m * 2 + 10);
    baby.max_load_factor(0.7f);

    ll cur = 1 % q;
    for (ll j = 0; j < m; ++j) {
        if (baby.find(cur) == baby.end()) baby[cur] = j;
        cur = (cur * k) % q;
    }

    ll km = modpow(k, m, q);
    ll invkm = inv_mod(km, q);
    ll gamma = r;
    ll steps = (d + m - 1) / m;

    for (ll i = 0; i <= steps; ++i) {
        unordered_map<ll, ll>::iterator it = baby.find(gamma);
        if (it != baby.end()) {
            ll t = i * m + it->second;
            ll tt = t % d;
            if (modpow(k, tt, q) == r) return tt;
        }
        gamma = (gamma * invkm) % q;
    }

    return -1;
}

bool crt_combine(ll &A, ll &M, ll a, ll d) {
    if (d == 1) return true;

    ll g = gcdll(M, d);
    ll diff = ((a % d) - (A % d) + d) % d;
    if (diff % g != 0) return false;

    ll dg = d / g;
    ll rhs = (diff / g) % dg;
    ll mg = (M / g) % dg;
    ll inv = inv_mod(mg, dg);
    ll x = (rhs * inv) % dg;

    ll lcm = (M / g) * d;
    ll nA = A + M * x;
    A = nA % lcm;
    M = lcm;

    return true;
}

bool analyze(ll k, ll g, ll r, ll &L, ll &a, ll &m, bool &finite) {
    L = 0;
    a = 0;
    m = 1;
    finite = false;

    if (g == 1) return true;

    vector<pair<ll, int> > fac = factorize(g);

    for (size_t idx = 0; idx < fac.size(); ++idx) {
        ll p = fac[idx].first;
        int alpha = fac[idx].second;

        ll q = 1;
        for (int i = 0; i < alpha; ++i) q *= p;

        if (k % p == 0) {
            int e = 0;
            ll kk = k;
            while (kk % p == 0) {
                ++e;
                kk /= p;
            }

            int T = (alpha + e - 1) / e;
            ll rq = r % q;

            if (rq != 0) {
                finite = true;
                return true;
            }

            if (L < T) L = T;
        } else {
            ll rq = r % q;
            if (rq % p == 0) return false;

            ll phi = q / p * (p - 1);
            ll d = multiplicative_order(k % q, q, phi);
            ll t0 = discrete_log(k % q, rq, q, d);

            if (t0 < 0) return false;
            if (!crt_combine(a, m, t0, d)) return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    if (!(cin >> n)) return 0;

    vector<ll> k(n), g(n), r(n);
    for (int i = 0; i < n; ++i) {
        cin >> k[i] >> g[i] >> r[i];
    }

    bool anyFinite = false;
    ll globalL = 0;
    ll A = 0, M = 1;
    bool possible = true;
    bool single = false;
    ll cand = -1;

    for (int i = 0; i < n && possible; ++i) {
        ll L, a, m;
        bool finite;

        if (!analyze(k[i], g[i], r[i], L, a, m, finite)) {
            possible = false;
            break;
        }

        if (finite) {
            anyFinite = true;
            break;
        }

        if (globalL < L) globalL = L;

        if (!single) {
            if (!crt_combine(A, M, a, m)) {
                possible = false;
                break;
            }

            if (M > LIM) {
                if (A <= LIM) {
                    single = true;
                    cand = A;
                } else {
                    possible = false;
                    break;
                }
            }
        } else {
            if (cand % m != a % m) {
                possible = false;
                break;
            }
        }
    }

    long long ans = -1;

    if (anyFinite) {
        for (ll t = 0; t <= 30; ++t) {
            bool ok = true;

            for (int i = 0; i < n; ++i) {
                ll val = modpow(k[i] % g[i], t, g[i]);
                ll want = r[i] % g[i];

                if (val != want) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                ans = t;
                break;
            }
        }
    } else if (possible) {
        if (single) {
            if (cand >= globalL && cand <= LIM) ans = cand;
        } else {
            ll start = A;

            if (start < globalL) {
                ll need = globalL - start;
                ll steps = (need + M - 1) / M;
                start += steps * M;
            }

            if (start <= LIM) ans = start;
        }
    }

    if (ans < 0) cout << "Impossible\n";
    else cout << ans << "\n";

    return 0;
}
