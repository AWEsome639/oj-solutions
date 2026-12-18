#include <bits/stdc++.h>

using namespace std;

static const int MOD = 998244353;
static const int ROOT = 3;

int mod_pow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    if (a < 0) a += MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

// Twiddle factor tables, tw_f[k][j] = root^(j * (MOD-1) / 2^k).
static vector<int> tw_f[21], tw_b[21];
static int table_ready = 0;

void ensure_table(int max_lg) {
    if (table_ready >= max_lg) return;
    for (int k = table_ready + 1; k <= max_lg; ++k) {
        int len = 1 << k;
        int half = len >> 1;
        int w = mod_pow(ROOT, (MOD - 1) / len);
        int iw = mod_pow(w, MOD - 2);
        tw_f[k].resize(half);
        tw_b[k].resize(half);
        tw_f[k][0] = 1;
        tw_b[k][0] = 1;
        for (int j = 1; j < half; ++j) {
            tw_f[k][j] = (int)((long long)tw_f[k][j - 1] * w % MOD);
            tw_b[k][j] = (int)((long long)tw_b[k][j - 1] * iw % MOD);
        }
    }
    table_ready = max_lg;
}

// In-place iterative NTT.
void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    int lg = 0;
    while ((1 << lg) < n) ++lg;
    ensure_table(lg);
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int k = 1; k <= lg; ++k) {
        int len = 1 << k;
        int half = len >> 1;
        const int *ws = (invert ? tw_b[k].data() : tw_f[k].data());
        for (int i = 0; i < n; i += len) {
            int *p = &a[i];
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = (int)((long long)ws[j] * p[j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                p[j] = x;
                p[j + half] = y;
            }
        }
    }
    if (invert) {
        int inv_n = mod_pow(n, MOD - 2);
        for (int i = 0; i < n; ++i)
            a[i] = (int)((long long)a[i] * inv_n % MOD);
    }
}

// Product of a and b truncated to at most `limit` coefficients.
vector<int> multiply(const vector<int> &a, const vector<int> &b, int limit) {
    if (a.empty() || b.empty() || limit <= 0) return vector<int>();
    int la = (int)a.size() < limit ? (int)a.size() : limit;
    int lb = (int)b.size() < limit ? (int)b.size() : limit;
    int full = la + lb - 1;
    int need = full < limit ? full : limit;
    int n = 1;
    while (n < full) n <<= 1;
    vector<int> fa(a.begin(), a.begin() + la);
    vector<int> fb(b.begin(), b.begin() + lb);
    fa.resize(n);
    fb.resize(n);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; ++i)
        fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

// Multiplicative inverse of a modulo x^n (a[0] must be invertible).
vector<int> poly_inv(const vector<int> &a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int cur = 1;
    while (cur < n) {
        int m = cur << 1;
        if (m > n) m = n;
        int len = (int)a.size() < m ? (int)a.size() : m;
        vector<int> f(a.begin(), a.begin() + len);
        vector<int> t = multiply(b, f, m);  // a * b mod x^m
        t.resize(m, 0);
        for (int i = 0; i < m; ++i)
            t[i] = (t[i] == 0) ? 0 : (MOD - t[i]);
        t[0] += 2;
        if (t[0] >= MOD) t[0] -= MOD;
        b = multiply(b, t, m);  // b * (2 - a*b) mod x^m
        b.resize(m, 0);
        cur = m;
    }
    b.resize(n, 0);
    return b;
}

// Inverse of 1..n modulo MOD.
static vector<int> inv_num(2, 0);

void prepare_inv(int n) {
    if ((int)inv_num.size() > n) return;
    int old = (int)inv_num.size();
    inv_num.resize(n + 1, 0);
    if (old < 1) {
        inv_num[0] = 0;
        old = 1;
    }
    inv_num[1] = 1;
    if (old < 2) old = 2;
    for (int i = old; i <= n; ++i)
        inv_num[i] = (int)((long long)(MOD - MOD / i) * inv_num[MOD % i] % MOD);
}

// Natural logarithm of a modulo x^n (a[0] must be 1).
vector<int> poly_log(const vector<int> &a, int n) {
    vector<int> res(n, 0);
    if (n <= 1) return res;
    prepare_inv(n);
    vector<int> der(n - 1, 0);
    int lim = (int)a.size() < n ? (int)a.size() : n;
    for (int i = 1; i < lim; ++i)
        der[i - 1] = (int)((long long)a[i] * i % MOD);
    vector<int> inva = poly_inv(a, n);
    vector<int> prod = multiply(der, inva, n - 1);
    prod.resize(n - 1, 0);
    for (int i = 1; i < n; ++i)
        res[i] = (int)((long long)prod[i - 1] * inv_num[i] % MOD);
    return res;
}

// exp(a) modulo x^n, requires a[0] == 0.
vector<int> poly_exp(const vector<int> &a, int n) {
    vector<int> b(1, 1);
    int cur = 1;
    while (cur < n) {
        int m = cur << 1;
        if (m > n) m = n;
        vector<int> lnb = poly_log(b, m);
        vector<int> f(m, 0);
        for (int i = 0; i < m; ++i) {
            int ai = i < (int)a.size() ? a[i] : 0;
            int v = ai - lnb[i];
            if (v < 0) v += MOD;
            f[i] = v;
        }
        f[0] += 1;
        if (f[0] >= MOD) f[0] -= MOD;
        b = multiply(b, f, m);  // b * (1 - ln b + a)
        b.resize(m, 0);
        cur = m;
    }
    b.resize(n, 0);
    return b;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;
    vector<int> a(n, 0);
    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) x = 0;
        x %= MOD;
        if (x < 0) x += MOD;
        a[i] = x;
    }
    vector<int> b = poly_exp(a, n);
    string out;
    out.reserve((size_t)n * 10);
    char buf[16];
    for (int i = 0; i < n; ++i) {
        int len = 0;
        int v = b[i];
        if (v == 0) {
            buf[len++] = '0';
        } else {
            char tmp[16];
            int tl = 0;
            while (v > 0) {
                tmp[tl++] = (char)('0' + v % 10);
                v /= 10;
            }
            while (tl > 0) buf[len++] = tmp[--tl];
        }
        if (i) out.push_back(' ');
        out.append(buf, len);
    }
    out.push_back('\n');
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
