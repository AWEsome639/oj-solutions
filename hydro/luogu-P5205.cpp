#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G = 3;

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
        int wlen = mod_pow(G, (MOD - 1) / len);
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
        for (int& x : a) x = (int)((long long)x * inv_n % MOD);
    }
}

vector<int> multiply(vector<int> a, vector<int> b, int limit = -1) {
    if (a.empty() || b.empty()) return vector<int>();
    if (limit >= 0) {
        if ((int)a.size() > limit) a.resize(limit);
        if ((int)b.size() > limit) b.resize(limit);
    }
    int total = (int)a.size() + (int)b.size() - 1;
    int need = (limit >= 0 && total > limit) ? limit : total;

    if (min(a.size(), b.size()) <= 32) {
        vector<int> res(need, 0);
        for (int i = 0; i < (int)a.size(); ++i) {
            if (a[i] == 0) continue;
            int maxj = min((int)b.size() - 1, need - 1 - i);
            for (int j = 0; j <= maxj; ++j) {
                res[i + j] = (res[i + j] + (long long)a[i] * b[j]) % MOD;
            }
        }
        return res;
    }

    int sz = 1;
    while (sz < total) sz <<= 1;
    a.resize(sz, 0);
    b.resize(sz, 0);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < sz; ++i) {
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    }
    ntt(a, true);
    a.resize(need);
    return a;
}

vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> res(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int m2 = min(m << 1, n);
        int sz = 1;
        while (sz < (m2 << 1)) sz <<= 1;

        vector<int> f(sz, 0), g(sz, 0);
        int copy_len = min(m2, (int)a.size());
        for (int i = 0; i < copy_len; ++i) f[i] = a[i];
        for (int i = 0; i < m; ++i) g[i] = res[i];

        ntt(f, false);
        ntt(g, false);
        for (int i = 0; i < sz; ++i) {
            int fg = (int)((long long)f[i] * g[i] % MOD);
            int v = 2 - fg;
            if (v < 0) v += MOD;
            g[i] = (int)((long long)g[i] * v % MOD);
        }
        ntt(g, true);

        res.resize(m2);
        for (int i = 0; i < m2; ++i) res[i] = g[i];
        m = m2;
    }
    return res;
}

vector<int> poly_sqrt(const vector<int>& a, int n) {
    vector<int> b(1, 1);
    const int inv2 = (MOD + 1) / 2;
    while ((int)b.size() < n) {
        int m = min((int)b.size() << 1, n);
        vector<int> inv_b = poly_inv(b, m);

        vector<int> at(m, 0);
        int copy_len = min(m, (int)a.size());
        for (int i = 0; i < copy_len; ++i) at[i] = a[i];

        vector<int> prod = multiply(at, inv_b, m);
        prod.resize(m, 0);

        vector<int> nb(m, 0);
        int old = (int)b.size();
        for (int i = 0; i < m; ++i) {
            int bi = (i < old) ? b[i] : 0;
            int s = bi + prod[i];
            if (s >= MOD) s -= MOD;
            nb[i] = (int)((long long)s * inv2 % MOD);
        }
        b.swap(nb);
    }
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> ans = poly_sqrt(a, n);
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
