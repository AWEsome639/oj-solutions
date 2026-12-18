#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

int mod_pow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return (int)result;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();

    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int length = 2; length <= n; length <<= 1) {
        int wlen = mod_pow(PRIMITIVE_ROOT, (MOD - 1) / length);
        if (invert) wlen = mod_pow(wlen, MOD - 2);

        for (int i = 0; i < n; i += length) {
            long long w = 1;
            int half = length >> 1;

            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);

                int sum = u + v;
                if (sum >= MOD) sum -= MOD;

                int diff = u - v;
                if (diff < 0) diff += MOD;

                a[i + j] = sum;
                a[i + j + half] = diff;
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

vector<int> poly_inverse(const vector<int>& a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;

    while (m < n) {
        int sz = m << 1;

        vector<int> f(sz, 0), g(sz, 0);
        int limit = min(sz, (int)a.size());

        for (int i = 0; i < limit; ++i) f[i] = a[i];
        for (int i = 0; i < m; ++i) g[i] = b[i];

        ntt(f, false);
        ntt(g, false);

        for (int i = 0; i < sz; ++i) {
            f[i] = (int)((long long)f[i] * g[i] % MOD);
        }
        ntt(f, true);

        for (int i = 0; i < m; ++i) f[i] = f[m + i];
        for (int i = m; i < sz; ++i) f[i] = 0;

        ntt(f, false);

        for (int i = 0; i < sz; ++i) {
            f[i] = (int)((long long)f[i] * g[i] % MOD);
        }
        ntt(f, true);

        vector<int> nb(sz, 0);

        for (int i = 0; i < m; ++i) {
            nb[i] = b[i];
            nb[m + i] = (f[i] == 0 ? 0 : MOD - f[i]);
        }

        b.swap(nb);
        m = sz;
    }

    b.resize(n);
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n);

    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        a[i] = (int)(x % MOD);
    }

    vector<int> b = poly_inverse(a, n);

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << b[i];
    }
    cout << '\n';

    return 0;
}
