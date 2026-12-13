#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long u64;
typedef long long ll;

static const u64 P = 1000000007ULL;
static const u64 MOD2 = P * P;              /* 1000000014000000049 < 2^63   */
static const u64 PHI2 = P * (P - 1ULL);     /* Euler phi of P^2             */
static const u64 INV6EXP = PHI2 - 1ULL;     /* inverse of 6 modulo P^2      */

static inline u64 mulmod(u64 a, u64 b) {
    /* a,b < P^2 ; write a = a1*P + a0 ; a*b = a0*b0 + (a0*b1 + a1*b0)*P (mod P^2) */
    u64 a1 = a / P, a0 = a % P;
    u64 b1 = b / P, b0 = b % P;
    u64 lo = (a0 * b0) % MOD2;
    u64 t = (a0 * b1 + a1 * b0) % P;
    u64 hi = (t * P) % MOD2;
    return (lo + hi) % MOD2;
}

static inline u64 addmod(u64 a, u64 b) {
    u64 s = a + b;
    if (s >= MOD2) s -= MOD2;
    return s;
}

static inline u64 submod(u64 a, u64 b) {
    return a >= b ? a - b : (a + MOD2 - b);
}

static u64 powmod2(u64 b, u64 e) {
    u64 r = 1ULL;
    b %= MOD2;
    while (e) {
        if (e & 1ULL) r = mulmod(r, b);
        b = mulmod(b, b);
        e >>= 1;
    }
    return r;
}

static u64 powmodp(u64 b, u64 e) {         /* arithmetic modulo P only */
    u64 r = 1ULL;
    b %= P;
    while (e) {
        if (e & 1ULL) r = (r * b) % P;
        b = (b * b) % P;
        e >>= 1;
    }
    return r;
}

static u64 isqrt_u64(u64 x) {
    if (x == 0) return 0;
    u64 r = (u64)sqrtl((long double)x);
    while (r > 0 && r * r > x) --r;
    while ((r + 1) <= 2000000000ULL && (r + 1) * (r + 1) <= x) ++r;
    return r;
}

int main() {
    int T;
    if (!(cin >> T)) return 0;
    if (T <= 0 || T > 100000) return 0;   /* statement bound is T <= 10 */
    vector<u64> ns(T), as(T);
    u64 maxA = 0, maxSqrt = 0;
    int got = 0;
    for (int i = 0; i < T; i++) {
        if (!(cin >> ns[i] >> as[i])) break;
        got++;
        if (as[i] > maxA) maxA = as[i];
        u64 s = isqrt_u64(ns[i]);
        if (s > maxSqrt) maxSqrt = s;
    }
    T = got;
    if (T == 0) return 0;

    const int CAP = 10000000;
    u64 want = maxA > (maxSqrt + 1) ? maxA : (maxSqrt + 1);
    int LIM = (int)(want > (u64)CAP ? (u64)CAP : want);
    if (LIM < 1) LIM = 1;

    /* ---- linear sieve for mu, then prefix sums of mu ---- */
    vector<int> primes;
    primes.reserve(700000);
    vector<signed char> mu((size_t)LIM + 1, 0);
    if (LIM >= 1) mu[1] = 1;
    if (LIM >= 2) {
        vector<char> comp((size_t)LIM + 1, 0);
        for (int i = 2; i <= LIM; i++) {
            if (!comp[(size_t)i]) {
                primes.push_back(i);
                mu[(size_t)i] = -1;
            }
            for (size_t k = 0; k < primes.size(); k++) {
                ll v = (ll)primes[k] * (ll)i;
                if (v > (ll)LIM) break;
                comp[(size_t)v] = 1;
                if (i % primes[k] == 0) {
                    mu[(size_t)v] = 0;
                    break;
                } else {
                    mu[(size_t)v] = (signed char)(-mu[(size_t)i]);
                }
            }
        }
        vector<char>().swap(comp);
    }

    /* |Mertens(x)| <= 1143 for every x <= 10^7, so a 16-bit prefix is safe  */
    vector<short> pref((size_t)LIM + 1, 0);
    {
        int run = 0;
        for (int i = 1; i <= LIM; i++) {
            run += (int)mu[(size_t)i];
            pref[(size_t)i] = (short)run;
        }
    }
    vector<signed char>().swap(mu);

    const u64 inv6 = powmod2(6ULL, INV6EXP);

    /* K(b) = b(b+1)(b+2)/6   (number of bead shapes on alphabet size b) */
    /* bead count = sum_{d<=a} mu(d) * K(a/d)  mod P^2 , computed by block decomposition */
    map<u64, u64> kmem;

    for (int tc = 0; tc < T; tc++) {
        u64 n = ns[tc], a = as[tc];

        u64 K;
        map<u64, u64>::iterator it = kmem.find(a);
        if (it != kmem.end()) {
            K = it->second;
        } else {
            u64 s = 0;
            u64 l = 1;
            while (l <= a) {
                u64 q = a / l;
                u64 r = a / q;
                if (r > a) r = a;
                ll cnt = (ll)pref[(size_t)r] - (ll)pref[(size_t)(l - 1)];
                if (cnt) {
                    u64 cc = (cnt < 0) ? (u64)(cnt + (ll)MOD2) : (u64)cnt;
                    u64 kb = mulmod(mulmod(q, q + 1ULL), mulmod(q + 2ULL, inv6));
                    s = addmod(s, mulmod(cc, kb));
                }
                l = r + 1;
            }
            K = s;
            kmem[a] = K;
        }

        u64 km1 = submod(K, 1ULL);

        /* factorize n */
        vector<pair<u64, int> > fac;
        u64 nn = n;
        for (size_t i = 0; i < primes.size(); i++) {
            ll p = primes[i];
            if (p * p > (ll)nn) break;
            if (nn % (u64)p == 0) {
                int c = 0;
                while (nn % (u64)p == 0) { nn /= (u64)p; c++; }
                fac.push_back(make_pair((u64)p, c));
            }
        }
        if (nn > 1) fac.push_back(make_pair(nn, 1));

        int nf = (int)fac.size();
        u64 S = 0;

        /* enumerate divisors d of n; phi(n/d) is computed exactly */
        vector<int> cnts((size_t)nf, 0);
        for (int i = 0; i < nf; i++) cnts[i] = fac[i].second;

        /* iterative dfs over exponent vectors */
        vector<int> idx((size_t)nf, 0);
        while (true) {
            u64 d = 1ULL;
            for (int i = 0; i < nf; i++) {
                for (int k = 0; k < idx[i]; k++) d *= fac[i].first;
            }
            u64 m = n / d;
            u64 phi = m;
            for (int i = 0; i < nf; i++) {
                if (idx[i] < cnts[i]) {
                    u64 p = fac[i].first;
                    phi = phi / p * (p - 1ULL);
                }
            }
            u64 f = addmod(powmod2(km1, d), mulmod(km1, (d % 2ULL == 0ULL) ? 1ULL : (MOD2 - 1ULL)));
            S = addmod(S, mulmod(phi % MOD2, f));

            int i = 0;
            while (i < nf) {
                if (idx[i] < cnts[i]) { idx[i]++; break; }
                idx[i] = 0; i++;
            }
            if (i == nf) break;
        }
        u64 ans;
        if (n % P != 0ULL) {
            u64 invn = powmod2(n % MOD2, INV6EXP);   /* n^(phi(P^2)-1) mod P^2 */
            ans = mulmod(S, invn) % P;
        } else {
            u64 mm = (n / P) % P;
            u64 sp = S / P;                          /* exact: S is a multiple of P */
            u64 invm = powmodp(mm, P - 2ULL);
            ans = (sp % P) * invm % P;
        }
        cout << ans << "\n";
    }
    return 0;
}
