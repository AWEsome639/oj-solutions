#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static int par[21];

static inline int getroot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static long long modpow(long long a, long long e) {
    long long r = 1;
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

    int n;
    long long m;
    if (!(cin >> n >> m)) return 0;
    m %= MOD;

    long long powm[21];
    powm[0] = 1;
    for (int i = 1; i <= n; ++i) {
        powm[i] = powm[i - 1] * m % MOD;
    }

    // parity[mask] = popcount(mask) mod 2
    const int PARMAX = 1 << 19;
    vector<unsigned char> parity(PARMAX, 0);
    for (int i = 1; i < PARMAX; ++i) {
        parity[i] = parity[i >> 1] ^ (i & 1);
    }

    long long numerator = 0;

    for (int t = 1; t <= n; ++t) {
        long long sum_new = 0;

        for (int len = 1; len <= t; ++len) {
            int d = t - len;       // possible earlier starting positions: 0 .. d-1
            int ref = d;           // the rightmost (suffix) occurrence starts here
            int limit = 1 << d;

            long long ways = 0;

            for (int mask = 0; mask < limit; ++mask) {
                for (int i = 0; i < t; ++i) par[i] = i;

                int comps = t;

                for (int a = 0; a < d; ++a) {
                    if ((mask >> a) & 1) {
                        int shift = ref - a;
                        for (int k = 0; k < len; ++k) {
                            int x = getroot(a + k);
                            int y = getroot(ref + k);
                            if (x != y) {
                                par[y] = x;
                                --comps;
                            }
                        }
                    }
                }

                if (parity[mask]) {
                    ways -= powm[comps];
                } else {
                    ways += powm[comps];
                }
            }

            ways %= MOD;
            if (ways < 0) ways += MOD;

            sum_new += ways;
            if (sum_new >= MOD) sum_new -= MOD;
        }

        numerator = (numerator + sum_new * powm[n - t]) % MOD;
    }

    long long denominator = powm[n];
    long long answer = numerator * modpow(denominator, MOD - 2) % MOD;
    cout << answer << '\n';

    return 0;
}
