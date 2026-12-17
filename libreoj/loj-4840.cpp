#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

static ll mulmod(ll a, ll b, ll m) {
    return (ll)((lll)a * b % m);
}
static ll powmod(ll a, ll e, ll m) {
    ll r = 1 % m;
    a %= m;
    while (e) {
        if (e & 1) r = mulmod(r, a, m);
        a = mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}
static bool isPrime(ll n) {
    if (n < 2) return false;
    static const ll small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (int i = 0; i < 12; i++)
        if (n % small[i] == 0) return n == small[i];
    ll d = n - 1;
    int r = 0;
    while ((d & 1) == 0) { d >>= 1; r++; }
    for (int i = 0; i < 12; i++) {
        ll a = small[i];
        ll x = powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int j = 0; j < r - 1; j++) {
            x = mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

int main() {
    ll N;
    if (scanf("%lld", &N) != 1) return 0;
    if (N < 2) { printf("NIE\n"); return 0; }
    if (isPrime(N)) { printf("%lld %lld\n", N, N); return 0; }

    // Phase 1: sieve primes <= min(N, 1e8), run two pointers.
    const int CAP = 100000000;
    int lim = (N < (ll)CAP ? (int)N : CAP);
    vector<char> comp((size_t)(lim / 2) + 1, 0);
    for (ll i = 3; i * i <= lim; i += 2) {
        if (!comp[(size_t)(i >> 1)]) {
            for (ll j = i * i; j <= lim; j += 2 * i)
                comp[(size_t)(j >> 1)] = 1;
        }
    }
    vector<int> primes;
    primes.reserve((size_t)(lim / 10) + 100);
    if (lim >= 2) primes.push_back(2);
    for (int i = 3; i <= lim; i += 2)
        if (!comp[(size_t)(i >> 1)]) primes.push_back(i);

    int l = 0;
    ll sum = 0;
    for (int r = 0; r < (int)primes.size(); r++) {
        sum += primes[r];
        while (sum > N && l <= r) { sum -= primes[l]; l++; }
        if (sum == N) {
            printf("%d %d\n", primes[l], primes[r]);
            return 0;
        }
    }
    // If N <= 1e8 every prime of a valid interval is <= N, so phase 1 is complete.
    if (N <= (ll)CAP) { printf("NIE\n"); return 0; }

    // Phase 2: intervals whose right endpoint is > 1e8.
    // Bound the number of terms: all >1e8 gives <= N/1e8 terms;
    // terms <=1e8 form a suffix of primes <=1e8 whose sum is <= N.
    ll suffix = 0;
    int mMax = 0;
    for (int i = (int)primes.size() - 1; i >= 0; i--) {
        if (suffix + primes[i] <= N) { suffix += primes[i]; mMax++; }
        else break;
    }
    ll Kmax = N / (ll)CAP + (ll)mMax + 2;

    vector<char> seg;
    vector<ll> left, right, cand;
    for (ll k = 2; k <= Kmax; k++) {
        ll mid = N / k;
        ll d = k * 32;
        if (d < 100) d = 100;
        for (int iter = 0; iter < 45; iter++) {
            ll L = mid - d;
            if (L < 2) L = 2;
            ll R = mid + d;
            size_t len = (size_t)(R - L + 1);
            seg.assign(len, 0);
            for (size_t idx = 0; idx < primes.size(); idx++) {
                ll p = primes[idx];
                ll pp = p * p;
                if (pp > R) break;
                ll start = ((L + p - 1) / p) * p;
                if (start < pp) start = pp;
                for (ll j = start; j <= R; j += p)
                    seg[(size_t)(j - L)] = 1;
            }
            left.clear();
            right.clear();
            for (ll x = mid; x >= L && (ll)left.size() < k; x--) {
                if (!seg[(size_t)(x - L)]) left.push_back(x);
            }
            for (ll x = mid + 1; x <= R && (ll)right.size() < k; x++) {
                if (!seg[(size_t)(x - L)]) right.push_back(x);
            }
            if ((ll)left.size() >= k && (ll)right.size() >= k) {
                reverse(left.begin(), left.end());
                cand.clear();
                cand.reserve(2 * (size_t)k);
                for (size_t i = 0; i < left.size(); i++) cand.push_back(left[i]);
                for (size_t i = 0; i < right.size(); i++) cand.push_back(right[i]);
                ll s = 0;
                for (ll i = 0; i < k; i++) s += cand[(size_t)i];
                for (size_t i = 0; i + (size_t)k <= cand.size(); i++) {
                    if (i > 0) s += cand[i + (size_t)k - 1] - cand[i - 1];
                    if (s == N) {
                        printf("%lld %lld\n", cand[i], cand[i + (size_t)k - 1]);
                        return 0;
                    }
                }
                break;
            }
            d *= 2;
        }
    }
    printf("NIE\n");
    return 0;
}
