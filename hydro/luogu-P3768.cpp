#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

static ll P;                 /* modulus, prime */
static int LIM = 1;          /* sieve limit */
static vector<unsigned int> pref;  /* pref[i] = sum_{k<=i} phi(k)*k^2 mod P */
static unordered_map<ll, unsigned int> memo;

static inline ull mulmod(ull a, ull b) { return a * b % P; }

static ll powmod(ll a, ll e) {
    ll r = 1 % P;
    a %= P;
    while (e > 0) {
        if (e & 1) r = (ll)mulmod((ull)r, (ull)a);
        a = (ll)mulmod((ull)a, (ull)a);
        e >>= 1;
    }
    return r;
}

/* sum_{i=1}^{x} i */
static inline ll sum1(ll x) {
    ll a = x % P, b = (x + 1) % P;
    ll inv2 = (P + 1) / 2;
    return (ll)mulmod(mulmod((ull)a, (ull)b), (ull)inv2);
}

static ll INV6;

/* sum_{i=1}^{x} i^2 */
static inline ll sum2(ll x) {
    ll a = x % P;
    ll b = (x + 1) % P;
    ll c = (2 * x + 1) % P;
    ll t = (ll)mulmod((ull)a, (ull)b);
    t = (ll)mulmod((ull)t, (ull)c);
    return (ll)mulmod((ull)t, (ull)INV6);
}

static void build(int lim) {
    pref.assign((size_t)lim + 1, 0);
    /* use pref itself as phi storage during the sieve */
    vector<int> primes;
    primes.reserve(lim / 10 + 10);
    vector<char> comp((size_t)lim + 1, 0);
    if (lim >= 1) pref[1] = 1;
    for (int i = 2; i <= lim; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            pref[i] = (unsigned int)(i - 1);
        }
        for (size_t k = 0; k < primes.size(); k++) {
            long long v = (long long)primes[k] * i;
            if (v > lim) break;
            comp[(size_t)v] = 1;
            if (i % primes[k] == 0) {
                pref[(size_t)v] = (unsigned int)((long long)pref[i] * primes[k]);
                break;
            } else {
                pref[(size_t)v] = (unsigned int)((long long)pref[i] * (primes[k] - 1));
            }
        }
    }
    /* turn phi values into prefix sums of phi(i)*i^2 mod P */
    unsigned int acc = 0;
    for (int i = 1; i <= lim; i++) {
        ll ph = (ll)pref[i] % P;
        ll sq = mulmod((ull)(i % P), (ull)(i % P));
        ll term = mulmod((ull)sq, (ull)ph);
        acc = (unsigned int)((acc + (unsigned int)term) % (unsigned int)P);
        pref[i] = acc;
    }
}

/* returns sum_{i=1}^{n} phi(i)*i^2 mod P */
static unsigned int Sf(ll n) {
    if (n <= (ll)LIM) return pref[(size_t)n];
    unordered_map<ll, unsigned int>::iterator it = memo.find(n);
    if (it != memo.end()) return it->second;
    ll t = sum1(n);
    ll res = (ll)mulmod((ull)t, (ull)t);  /* sum_{i<=n} i^3 */
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ll s = sum2(r) - sum2(l - 1);
        if (s < 0) s += P;
        ll sub = (ll)mulmod((ull)s, (ull)Sf(n / l));
        res -= sub;
        res %= P;
        if (res < 0) res += P;
    }
    memo[n] = (unsigned int)res;
    return (unsigned int)res;
}

int main() {
    ll n;
    if (scanf("%lld %lld", &P, &n) != 2) return 0;
    INV6 = powmod(6, P - 2);

    ll lim = (ll)pow((double)n, 2.0 / 3.0);
    if (lim < 1) lim = 1;
    if (lim > n) lim = n;
    if (lim > 5000000) lim = 5000000;
    LIM = (int)lim;
    build(LIM);
    memo.reserve(1 << 19);

    ll ans = 0;
    for (ll l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ll cnt = (ll)Sf(r) - (ll)Sf(l - 1);
        cnt %= P;
        if (cnt < 0) cnt += P;
        ll q = sum1(n / l);
        ll sq = (ll)mulmod((ull)q, (ull)q);
        ans += (ll)mulmod((ull)cnt, (ull)sq);
        ans %= P;
    }
    printf("%lld\n", ans % P);
    return 0;
}
