#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int ROOT = 3;

int mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        int wlen = mod_pow(ROOT, (MOD - 1) / len);
        if (invert) wlen = mod_pow(wlen, MOD - 2);

        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);

                int x = u + v;
                if (x >= MOD) x -= MOD;

                int y = u - v;
                if (y < 0) y += MOD;

                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }

    if (invert) {
        int inv_n = mod_pow(n, MOD - 2);
        for (int i = 0; i < n; ++i) {
            a[i] = (int)((long long)a[i] * inv_n % MOD);
        }
    }
}

vector<int> convolution(vector<int> a, vector<int> b) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;

    a.resize(n);
    b.resize(n);

    ntt(a, false);
    ntt(b, false);

    for (int i = 0; i < n; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }

    ntt(a, true);
    a.resize(need);
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> fact(n + 1), inv_fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) {
        fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    }

    inv_fact[n] = mod_pow(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) {
        inv_fact[i - 1] = (int)((long long)inv_fact[i] * i % MOD);
    }

    vector<int> a(n + 1), b(n + 1);

    for (int k = 0; k <= n; ++k) {
        long long geom;

        if (k == 0) {
            geom = 1;
        } else if (k == 1) {
            geom = n + 1;
        } else {
            long long numerator = (mod_pow(k, n + 1) - 1LL + MOD) % MOD;
            long long inv_den = mod_pow(k - 1, MOD - 2);
            geom = numerator * inv_den % MOD;
        }

        a[k] = (int)(geom * inv_fact[k] % MOD);
        b[k] = inv_fact[k];

        if (k & 1) {
            b[k] = MOD - b[k];
        }
    }

    vector<int> c = convolution(a, b);

    long long answer = 0;
    long long pow2 = 1;

    for (int j = 0; j <= n; ++j) {
        long long term = pow2 * fact[j] % MOD;
        term = term * c[j] % MOD;

        answer += term;
        if (answer >= MOD) answer -= MOD;

        pow2 = pow2 * 2 % MOD;
    }

    cout << answer % MOD << '\n';
    return 0;
}
