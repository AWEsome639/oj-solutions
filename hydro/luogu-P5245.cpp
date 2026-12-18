#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int G = 3;
static const int MAXL = 20;

int root_pw[MAXL + 1], inv_root_pw[MAXL + 1];

long long mod_pow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void init_roots() {
    for (int lg = 1; lg <= MAXL; ++lg) {
        int len = 1 << lg;
        root_pw[lg] = (int)mod_pow(G, (MOD - 1) / len);
        inv_root_pw[lg] = (int)mod_pow(root_pw[lg], MOD - 2);
    }
}

void ntt(vector<int>& a) {
    int n = (int)a.size();
    for (int len = n; len > 1; len >>= 1) {
        int half = len >> 1;
        int lg = 0;
        while ((1 << lg) < len) ++lg;
        int wlen = root_pw[lg];
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = a[i + j + half];
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = (int)(w * y % MOD);
                w = w * wlen % MOD;
            }
        }
    }
}

void intt(vector<int>& a) {
    int n = (int)a.size();
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        int lg = 0;
        while ((1 << lg) < len) ++lg;
        int wlen = inv_root_pw[lg];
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
    int inv_n = (int)mod_pow(n, MOD - 2);
    for (int& x : a) x = (int)((long long)x * inv_n % MOD);
}

vector<int> multiply(const vector<int>& a, const vector<int>& b, int limit) {
    if (a.empty() || b.empty() || limit <= 0) return vector<int>();
    int na = (int)a.size();
    int nb = (int)b.size();
    if (na > limit) na = limit;
    if (nb > limit) nb = limit;
    int full = na + nb - 1;
    int need = min(full, limit);
    if (min(na, nb) <= 32) {
        vector<int> res(need, 0);
        for (int i = 0; i < na; ++i) {
            if (a[i] == 0) continue;
            int up = min(nb, need - i);
            for (int j = 0; j < up; ++j) {
                res[i + j] = (res[i + j] + (long long)a[i] * b[j]) % MOD;
            }
        }
        return res;
    }
    int sz = 1;
    while (sz < full) sz <<= 1;
    vector<int> fa(sz, 0), fb(sz, 0);
    for (int i = 0; i < na; ++i) fa[i] = a[i];
    for (int i = 0; i < nb; ++i) fb[i] = b[i];
    ntt(fa);
    ntt(fb);
    for (int i = 0; i < sz; ++i) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    intt(fa);
    fa.resize(need);
    return fa;
}

vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> res(1, (int)mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int m2 = min(m << 1, n);
        vector<int> f;
        int fsz = min((int)a.size(), m2);
        f.assign(a.begin(), a.begin() + fsz);
        vector<int> t = multiply(f, res, m2);
        t.resize(m2, 0);
        for (int& x : t) {
            if (x != 0) x = MOD - x;
        }
        t[0] += 2;
        if (t[0] >= MOD) t[0] -= MOD;
        res = multiply(res, t, m2);
        res.resize(m2, 0);
        m = m2;
    }
    return res;
}

vector<int> inv_num;

vector<int> poly_log(const vector<int>& a, int n) {
    if (n == 0) return vector<int>();
    vector<int> der;
    int asz = min((int)a.size(), n);
    if (asz > 1) {
        der.resize(asz - 1);
        for (int i = 1; i < asz; ++i) der[i - 1] = (int)((long long)i * a[i] % MOD);
    } else {
        der.resize(0);
    }
    vector<int> inva = poly_inv(a, n);
    vector<int> prod = multiply(der, inva, max(0, n - 1));
    vector<int> res(n, 0);
    for (int i = 1; i < n; ++i) {
        if (i - 1 < (int)prod.size()) {
            res[i] = (int)((long long)prod[i - 1] * inv_num[i] % MOD);
        }
    }
    return res;
}

vector<int> poly_exp(const vector<int>& f, int n) {
    vector<int> g(1, 1);
    int m = 1;
    while (m < n) {
        int m2 = min(m << 1, n);
        vector<int> lg = poly_log(g, m2);
        vector<int> t(m2, 0);
        for (int i = 0; i < m2; ++i) {
            int fi = (i < (int)f.size() ? f[i] : 0);
            int v = fi - lg[i];
            if (v < 0) v += MOD;
            t[i] = v;
        }
        t[0] += 1;
        if (t[0] >= MOD) t[0] -= MOD;
        g = multiply(g, t, m2);
        g.resize(m2, 0);
        m = m2;
    }
    return g;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string ks;
    cin >> n >> ks;
    long long k = 0;
    for (char c : ks) k = (k * 10 + (c - '0')) % MOD;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    init_roots();
    inv_num.assign(n + 1, 0);
    if (n >= 1) inv_num[1] = 1;
    for (int i = 2; i <= n; ++i) {
        inv_num[i] = (int)(MOD - (long long)(MOD / i) * inv_num[MOD % i] % MOD);
    }
    vector<int> lg = poly_log(a, n);
    for (int i = 0; i < n; ++i) lg[i] = (int)((long long)lg[i] * k % MOD);
    vector<int> b = poly_exp(lg, n);
    b.resize(n, 0);
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << b[i];
    }
    cout << '\n';
    return 0;
}
