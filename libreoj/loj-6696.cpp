#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 19491001;

static ll modpow(ll a, ll e) {
    a %= MOD;
    if (a < 0) a += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    int k, d;
    if (!(cin >> n >> k >> d)) return 0;
    if (n % d != 0) { cout << 0 << '\n'; return 0; }
    if (k == 0) { cout << (n == 0 ? 1 : 0) << '\n'; return 0; }

    /* primitive d-th root of unity modulo MOD (MOD is prime, 12 | MOD-1) */
    ll g = 2;
    ll phi = MOD - 1;
    vector<ll> pf;
    ll tt = phi;
    for (ll p = 2; p * p <= tt; ++p) {
        if (tt % p == 0) {
            pf.push_back(p);
            while (tt % p == 0) tt /= p;
        }
    }
    if (tt > 1) pf.push_back(tt);
    for (;; ++g) {
        bool ok = true;
        for (size_t i = 0; i < pf.size(); ++i)
            if (modpow(g, phi / pf[i]) == 1) { ok = false; break; }
        if (ok) break;
    }
    ll omega = modpow(g, phi / d);

    int off = k + 3;
    int W = 2 * k + 7;
    vector<int> H((size_t)W * W, 0);
    vector<int> inv(2 * k + 5, 1);
    for (int i = 2; i < (int)inv.size(); ++i)
        inv[i] = (int)((MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD);
    /* inv[t] = 1/t for small t; we need inverse of (p-k) = -(k-p), use inv[k-p] */
    #define CELL(p,q) ((size_t)((p) + off) * W + ((q) + off))

    if (d == 4) {
        H[CELL(k, 0)] = 1;
        for (int p = k - 1; p >= -k; --p) {
            int qmax = k - abs(p);
            int want = ((k - p) & 1);
            int q = qmax;
            if (((q & 1) + 2) % 2 != want) --q;
            int ipk = inv[k - p];          /* 1/(k-p) = -1/(p-k) */
            for (; q >= -qmax; q -= 2) {
                ll v1 = (ll)(p + 1);
                ll v2 = (ll)(p + 2 + k);
                ll h1 = (ll)H[CELL(p + 1, q - 1)] + H[CELL(p + 1, q + 1)];
                ll h2 = (ll)H[CELL(p + 2, q)];
                ll val = (v1 % MOD + MOD) % MOD * (h1 % MOD) % MOD;
                val = (val + (v2 % MOD + MOD) % MOD * (h2 % MOD)) % MOD;
                /* h[p,q] = val / (k-p) */
                H[CELL(p, q)] = (int)(val * ipk % MOD);
            }
        }
    } else {
        /* d == 6, top row (a=1 monomials x and x*y^{-1}): C(k, -q) */
        for (int t = 0; t <= k; ++t) {
            ll comb = 1;
            if (t > 0) {
                /* compute C(k,t) iteratively using inverse[t] */
                ll prev = H[CELL(k, -(t - 1))];
                comb = prev * (k - t + 1) % MOD * inv[t] % MOD;
            }
            H[CELL(k, -t)] = (int)comb;
        }
        for (int p = k - 1; p >= -k; --p) {
            int qmin = max(-k, -k - p);
            int qmax = min(k, k - p);
            int ipk = inv[k - p];
            for (int q = qmax; q >= qmin; --q) {
                ll a = (ll)H[CELL(p, q + 1)];
                ll b = (ll)H[CELL(p + 1, q - 1)] + H[CELL(p + 1, q + 1)];
                ll c = (ll)H[CELL(p + 2, q - 1)] + H[CELL(p + 2, q)];
                ll cp = (ll)p - k; if (cp < 0) cp += MOD;
                ll c1 = (ll)p + 1; c1 %= MOD; if (c1 < 0) c1 += MOD;
                ll c2 = (ll)p + 2 + k; c2 %= MOD;
                ll val = cp * (a % MOD) % MOD;
                val = (val + c1 * (b % MOD)) % MOD;
                val = (val + c2 * (c % MOD)) % MOD;
                H[CELL(p, q)] = (int)(val * ipk % MOD);
            }
        }
    }

    ll sum = 0;
    int orbit = d;
    if (d == 4) {
        for (int a = 1; a <= k; ++a) {
            int bmax = k - a;
            int b0 = ((a & 1) == (k & 1)) ? 0 : 1;
            for (int b = b0; b <= bmax; b += 2) {
                ll h = H[CELL(a, b)];
                if (!h) continue;
                ll s = ((ll)a + (ll)b * omega) % MOD;
                ll pw = modpow(s, n);
                sum = (sum + (ll)orbit * h % MOD * pw) % MOD;
            }
        }
    } else {
        for (int a = 1; a <= k; ++a) {
            for (int b = 0; b <= k - a; ++b) {
                ll h = H[CELL(a, b)];
                if (!h) continue;
                ll s = ((ll)a + (ll)b * omega) % MOD;
                ll pw = modpow(s, n);
                sum = (sum + (ll)orbit * h % MOD * pw) % MOD;
            }
        }
    }
    ll invd = modpow(d, MOD - 2);
    ll factor = modpow(invd, k);
    ll ans = sum * factor % MOD;
    cout << ans << '\n';
    return 0;
}
// Time: O(k^2 * d + k^2 * log n), Memory: O(k^2)
