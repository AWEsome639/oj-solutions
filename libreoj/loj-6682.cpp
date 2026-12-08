// LibreOJ #6682 「梦中的数论」
// Ans = sum_{i=1..n} C(d(i),2) = (T(n)-U(n))/2 mod 998244353
//   T(n) = sum d(i)^2  : Min_25 sieve (f(p)=4, f(p^e)=(e+1)^2)
//   U(n) = sum d(i)    : divisor-block O(sqrt n)
// C++14, no std::gcd/lcm/clamp/optional; no std::function in hot path.
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const int MOD = 998244353;
static const int INV2 = 499122177;   // 2^{-1} mod 998244353

static ll n;
static int sqn, cnt;                 // cnt = |{ floor(n/i) }|
static vector<ll> val;               // descending: val[0] = n
static vector<int> g;                // g = 4*pi(v) mod MOD (after sieve)
static vector<int> id1, id2;         // id of value v: v<=sqn -> id1[v], else id2[n/v]
static vector<int> primes;

static inline int pos(ll v) {
    return v <= (ll)sqn ? id1[(int)v] : id2[(int)(n / v)];
}

// sum over 2 <= m <= x, all prime factors of m >= primes[j], of f(m)=d(m)^2 (mod MOD)
static ll S(ll x, int j) {
    if (x < 2) return 0;
    ll res = (g[pos(x)] - 4LL * j % MOD + MOD) % MOD;   // prime part
    for (int k = j; k < (int)primes.size(); k++) {
        ll p = primes[k];
        if (p * p > x) break;
        ll pe = p;                                    // p^e
        for (int e = 1; pe * p <= x; e++) {
            ll a = (ll)(e + 1) * (e + 1) % MOD;       // f(p^e)
            ll b = (ll)(e + 2) * (e + 2) % MOD;       // f(p^(e+1))
            res += a * S(x / pe, k + 1) % MOD + b;
            res %= MOD;
            pe *= p;
        }
    }
    return res;
}

int main() {
    if (scanf("%lld", &n) != 1) return 0;

    sqn = (int)sqrtl((long double)n);
    while ((ll)(sqn + 1) * (sqn + 1) <= n) ++sqn;
    while ((ll)sqn * sqn > n) --sqn;

    // ---- primes up to sqrt(n) (linear sieve) ----
    vector<char> comp(sqn + 1, 0);
    for (int i = 2; i <= sqn; ++i) {
        if (!comp[i]) primes.push_back(i);
        for (size_t j = 0; j < primes.size() && (ll)i * primes[j] <= sqn; ++j) {
            comp[i * primes[j]] = 1;
            if (i % primes[j] == 0) break;
        }
    }

    // ---- discretize floor(n/i) ----
    id1.assign(sqn + 2, -1);
    id2.assign(sqn + 2, -1);
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ll v = n / l;
        int idx = (int)val.size();
        val.push_back(v);
        if (v <= (ll)sqn) id1[(int)v] = idx;
        else id2[(int)(n / v)] = idx;
        g.push_back((int)((v - 1) % MOD * 4 % MOD));   // init: 4*(v-1)
    }
    cnt = (int)val.size();

    // ---- prime-count sieve: g(v) = 4*pi(v) ----
    for (int i = 0; i < (int)primes.size(); ++i) {
        ll p = primes[i];
        ll p2 = p * p;
        if (p2 > n) break;
        ll sp = 4LL * i % MOD;                        // 4*pi(p-1) = 4*i
        for (int j = 0; j < cnt && val[j] >= p2; ++j) {
            int k = pos(val[j] / p);
            ll sub = g[k] - sp;
            sub %= MOD;
            if (sub < 0) sub += MOD;
            g[j] = (int)((g[j] - sub + MOD) % MOD);
        }
    }

    // ---- T(n) = sum d(i)^2 ----
    ll T = (S(n, 0) + 1) % MOD;

    // ---- U(n) = sum d(i) = sum floor(n/i) ----
    ll U = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        U = (U + (ll)((r - l + 1) % MOD) * ((n / l) % MOD)) % MOD;
    }

    ll ans = (T - U + MOD) % MOD * INV2 % MOD;
    printf("%lld\n", ans);
    return 0;
}
