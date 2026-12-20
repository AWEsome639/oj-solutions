#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
typedef long long ll;

static const ull MOD = 1000000007ULL;

static ull pw(ull b, ull e) {
    ull r = 1ULL;
    b %= MOD;
    while (e) {
        if (e & 1ULL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static ull inv_mod(ull a) { return pw(a, MOD - 2ULL); }

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    const int LIM = 1600;
    vector<ull> iv(LIM + 1, 0);
    iv[1] = 1ULL;
    for (int i = 2; i <= LIM; i++)
        iv[i] = (MOD - (MOD / (ull)i) * iv[MOD % (ull)i] % MOD) % MOD;

    while (T--) {
        ll n, p;
        ull m, k;
        if (scanf("%lld %lld %llu %llu", &n, &p, &m, &k) != 4) break;

        // no decrement at all: x never decreases, so it can never become 0
        if (k == 0ULL) {
            puts("-1");
            continue;
        }

        // m == 0: the whole process is deterministic
        if (m == 0ULL) {
            ll x = p, rounds = 0;
            while (x > 0 && rounds <= n + 2) {
                rounds++;
                if (x < n) x++;      // increment step
                x -= (ll)k;          // k forced decrements
                if (x < 0) x = 0;
            }
            if (x == 0) printf("%lld\n", rounds % (ll)MOD);
            else puts("-1");
            continue;
        }

        // m >= 1, k >= 1
        ull invmp1 = inv_mod((m % MOD + 1ULL) % MOD);   // 1/(m+1)
        ull b = invmp1;                                 // one decrement
        ull oneMinusB = (m % MOD) * b % MOD;            // m/(m+1)
        ull P0 = pw(oneMinusB, k);                      // P(D = 0)
        ull rm = inv_mod(m % MOD);                      // 1/m

        // P[j] = C(k,j) * b^j * (1-b)^(k-j)
        vector<ull> P(n + 1, 0);
        P[0] = P0;
        for (int j = 1; j <= (int)n; j++) {
            ll f = (ll)k - (ll)j + 1;
            ull fm = (ull)((f % (ll)MOD + (ll)MOD) % (ll)MOD);
            P[j] = P[j - 1] * fm % MOD * iv[j] % MOD * rm % MOD;
        }

        ull A = b;                                      // increment prob, x < n
        ull omA = (1ULL + MOD - A) % MOD;
        ull invAP0 = inv_mod(A * P0 % MOD);

        // E[x] = u[x] * E[1] + v[x]
        vector<ull> u(n + 2, 0), v(n + 2, 0);
        u[1] = 1ULL;
        v[1] = 0ULL;

        for (int x = 1; x <= (int)n - 1; x++) {
            ull s1u = 0, s1v = 0, s0u = 0, s0v = 0;
            for (int i = 0; i < x; i++) {
                ull cu = u[x - i], cv = v[x - i];
                ull pa = P[i + 1], pb = P[i];
                s1u = (s1u + pa * cu) % MOD;
                s1v = (s1v + pa * cv) % MOD;
                s0u = (s0u + pb * cu) % MOD;
                s0v = (s0v + pb * cv) % MOD;
            }
            ull ru = (u[x] + 2ULL * MOD - A * s1u % MOD - omA * s0u % MOD) % MOD;
            ull rv = (v[x] + 2ULL * MOD - 1ULL - A * s1v % MOD - omA * s0v % MOD) % MOD;
            u[x + 1] = ru * invAP0 % MOD;
            v[x + 1] = rv * invAP0 % MOD;
        }

        // last equation: E[n] = 1 + sum_{j=0}^{n-1} P[j] * E[n-j]
        ull coef = u[n];
        ull con = 1ULL;
        for (int j = 0; j < (int)n; j++) {
            coef = (coef + MOD - P[j] * u[n - j] % MOD) % MOD;
            con = (con + P[j] * v[n - j] % MOD) % MOD;
        }
        ull rhs = (con + MOD - v[n]) % MOD;
        ull c = rhs * inv_mod(coef) % MOD;

        ull ans = (u[p] * c + v[p]) % MOD;
        printf("%llu\n", ans);
    }
    return 0;
}
