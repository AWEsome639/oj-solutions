#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000003LL;
static const long long MOD2 = MOD * MOD;
static unsigned int invv[1000005];
static unsigned int harm[1000005];
static unsigned long long fact2[1000005];

inline unsigned long long mulmod2(unsigned long long a, unsigned long long b) {
    const unsigned long long BASE = 1ULL << 20;
    unsigned long long ah = a >> 20;
    unsigned long long al = a & (BASE - 1);
    unsigned long long r = (ah * b) % MOD2;
    r = (r * BASE) % MOD2;
    r = (r + (al * b) % MOD2) % MOD2;
    return r;
}

unsigned long long pow2(unsigned long long a, long long e) {
    unsigned long long r = 1;
    while (e > 0) {
        if (e & 1) r = mulmod2(r, a);
        a = mulmod2(a, a);
        e >>= 1;
    }
    return r;
}

long long powp(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

unsigned long long unit_fact(long long n) {
    long long a = n / MOD;
    long long b = n % MOD;
    unsigned long long res = pow2(fact2[MOD - 1], a);
    res = mulmod2(res, fact2[b]);
    unsigned long long corr = (1ULL + ((unsigned long long)a * MOD % MOD2) * harm[b] % MOD2) % MOD2;
    res = mulmod2(res, corr);
    return res;
}

unsigned long long binom2(long long n, long long k) {
    if (k < 0 || k > n) return 0;
    long long vn = n / MOD;
    long long vk = k / MOD;
    long long vnk = (n - k) / MOD;
    long long v = vn - vk - vnk;

    unsigned long long un = unit_fact(n);
    unsigned long long uk = unit_fact(k);
    unsigned long long unk = unit_fact(n - k);

    unsigned long long num = mulmod2(un, fact2[vn]);
    unsigned long long den = mulmod2(uk, unk);
    den = mulmod2(den, fact2[vk]);
    den = mulmod2(den, fact2[vnk]);

    long long phi = MOD2 - MOD;
    unsigned long long invden = pow2(den, phi - 1);
    unsigned long long res = mulmod2(num, invden);
    if (v > 0) res = mulmod2(res, MOD);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    invv[1] = 1;
    for (long long i = 2; i < MOD; ++i) {
        invv[i] = (unsigned int)(MOD - (MOD / i) * invv[MOD % i] % MOD);
    }

    harm[0] = 0;
    for (long long i = 1; i < MOD; ++i) {
        unsigned int t = harm[i - 1] + invv[i];
        if (t >= MOD) t -= MOD;
        harm[i] = t;
    }

    fact2[0] = 1;
    for (long long i = 1; i < MOD; ++i) {
        fact2[i] = mulmod2(fact2[i - 1], i);
    }

    int T;
    cin >> T;
    while (T--) {
        long long N, K;
        cin >> N >> K;

        long long ans;
        if (K > N - 3) {
            ans = 0;
        } else {
            unsigned long long c1 = binom2(N - 3, K);
            unsigned long long c2 = binom2(N + K - 1, K);
            unsigned long long A = mulmod2(c1, c2);
            long long d = K + 1;

            if (d % MOD != 0) {
                ans = (long long)(A % MOD) * powp(d % MOD, MOD - 2) % MOD;
            } else {
                unsigned long long q = (A % MOD2) / MOD;
                long long d1 = d / MOD;
                ans = (long long)(q % MOD) * powp(d1 % MOD, MOD - 2) % MOD;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
