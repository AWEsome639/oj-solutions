#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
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
        int wlen = (int)mod_pow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = (int)mod_pow(wlen, MOD - 2);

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
        long long inv_n = mod_pow(n, MOD - 2);
        for (int& x : a) {
            x = (int)(x * inv_n % MOD);
        }
    }
}

vector<int> convolution(vector<int> a, vector<int> b, int need) {
    if (a.empty() || b.empty()) return vector<int>();

    int total = (int)a.size() + (int)b.size() - 1;
    int sz = 1;
    while (sz < total) sz <<= 1;

    a.resize(sz);
    b.resize(sz);

    ntt(a, false);
    ntt(b, false);

    for (int i = 0; i < sz; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }

    ntt(a, true);

    if ((int)a.size() > need) a.resize(need);
    return a;
}

vector<int> poly_inverse(const vector<int>& a, int n) {
    vector<int> res(1, (int)mod_pow(a[0], MOD - 2));
    int len = 1;

    while (len < n) {
        int m = min(len << 1, n);

        vector<int> f(m, 0);
        for (int i = 0; i < m && i < (int)a.size(); ++i) {
            f[i] = a[i];
        }

        vector<int> t = convolution(f, res, m);
        t.resize(m, 0);

        for (int i = 0; i < m; ++i) {
            if (t[i] != 0) t[i] = MOD - t[i];
        }
        t[0] += 2;
        if (t[0] >= MOD) t[0] -= MOD;

        res = convolution(res, t, m);
        res.resize(m, 0);
        len = m;
    }

    res.resize(n);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n, 0);
    a[0] = 1;

    for (int i = 1; i < n; ++i) {
        int x;
        cin >> x;
        a[i] = (x == 0 ? 0 : MOD - x);
    }

    vector<int> f = poly_inverse(a, n);

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << f[i];
    }
    cout << '\n';

    return 0;
}
