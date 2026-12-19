#include <bits/stdc++.h>
using namespace std;

static const int MOD = 167772161;
static const int G = 3;

static int mod_pow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static int froot[26], iroot[26];

static void init_roots() {
    for (int i = 1; i <= 25; ++i) {
        froot[i] = mod_pow(G, (MOD - 1) >> i);
        iroot[i] = mod_pow(froot[i], MOD - 2);
    }
}

static void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    if (n <= 1) return;
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            int t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }
    for (int len = 2, lg = 1; len <= n; len <<= 1, ++lg) {
        int wlen = invert ? iroot[lg] : froot[lg];
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)((long long)w * a[i + j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = (int)((long long)w * wlen % MOD);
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

static vector<int> multiply(const vector<int>& A, const vector<int>& B, int limit) {
    if (limit <= 0 || A.empty() || B.empty()) return vector<int>();
    int na = (int)A.size();
    if (na > limit) na = limit;
    int nb = (int)B.size();
    if (nb > limit) nb = limit;
    int rs = na + nb - 1;
    if (rs > limit) rs = limit;
    if ((long long)na * nb <= 4096) {
        vector<int> c(rs, 0);
        for (int i = 0; i < na; ++i) {
            long long ai = A[i];
            if (ai == 0) continue;
            int up = nb;
            if (i + up > rs) up = rs - i;
            for (int j = 0; j < up; ++j) {
                c[i + j] = (int)((c[i + j] + ai * B[j]) % MOD);
            }
        }
        return c;
    }
    int sz = 1;
    while (sz < na + nb - 1) sz <<= 1;
    vector<int> fa(sz, 0), fb(sz, 0);
    for (int i = 0; i < na; ++i) fa[i] = A[i];
    for (int i = 0; i < nb; ++i) fb[i] = B[i];
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; ++i) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(rs);
    return fa;
}

static vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        if (m * 2 <= n) {
            int m2 = m * 2;
            int sz = m2;
            vector<int> fa(sz, 0), fb(sz, 0);
            int la = (int)a.size();
            if (la > m2) la = m2;
            for (int i = 0; i < la; ++i) fa[i] = a[i];
            for (int i = 0; i < m; ++i) fb[i] = b[i];
            ntt(fa, false);
            ntt(fb, false);
            for (int i = 0; i < sz; ++i) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
            ntt(fa, true);
            vector<int> ep(sz, 0);
            for (int i = 0; i < m; ++i) ep[i] = fa[m + i];
            ntt(ep, false);
            for (int i = 0; i < sz; ++i) ep[i] = (int)((long long)ep[i] * fb[i] % MOD);
            ntt(ep, true);
            b.resize(m2, 0);
            for (int i = 0; i < m; ++i) b[m + i] = ep[i] ? MOD - ep[i] : 0;
            m = m2;
        } else {
            int m2 = n;
            int la = (int)a.size();
            if (la > m2) la = m2;
            vector<int> ac(la);
            for (int i = 0; i < la; ++i) ac[i] = a[i];
            vector<int> t = multiply(ac, b, m2);
            for (int i = 0; i < (int)t.size(); ++i) t[i] = t[i] ? MOD - t[i] : 0;
            t[0] += 2;
            if (t[0] >= MOD) t[0] -= MOD;
            b = multiply(b, t, m2);
            b.resize(m2, 0);
            m = m2;
        }
    }
    b.resize(n, 0);
    return b;
}

static vector<int> inv_table;

static vector<int> poly_ln(const vector<int>& a, int n) {
    if (n <= 0) return vector<int>();
    vector<int> inva = poly_inv(a, n);
    vector<int> d;
    if (a.size() > 1) {
        d.resize(a.size() - 1);
        for (size_t i = 1; i < a.size(); ++i) {
            d[i - 1] = (int)((long long)a[i] * (long long)i % MOD);
        }
    }
    vector<int> q = multiply(d, inva, n - 1);
    vector<int> r(n, 0);
    for (int i = 0; i < (int)q.size() && i + 1 < n; ++i) {
        r[i + 1] = (int)((long long)q[i] * inv_table[i + 1] % MOD);
    }
    return r;
}

static vector<int> poly_exp(const vector<int>& g, int n) {
    vector<int> b(1, 1);
    int m = 1;
    while (m < n) {
        int m2 = m * 2;
        if (m2 > n) m2 = n;
        vector<int> lnb = poly_ln(b, m2);
        vector<int> t(m2 - m);
        for (int i = m; i < m2; ++i) {
            int gv = (i < (int)g.size()) ? g[i] : 0;
            int lv = (i < (int)lnb.size()) ? lnb[i] : 0;
            int v = gv - lv;
            if (v < 0) v += MOD;
            t[i - m] = v;
        }
        vector<int> corr = multiply(b, t, m2 - m);
        vector<int> nb(m2, 0);
        for (int i = 0; i < m; ++i) nb[i] = b[i];
        for (int i = 0; i < (int)corr.size(); ++i) nb[m + i] = corr[i];
        b.swap(nb);
        m = m2;
    }
    b.resize(n, 0);
    return b;
}

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    if (k > n) {
        string out;
        for (int i = 0; i <= n; ++i) {
            if (i) out.push_back(' ');
            out.push_back('0');
        }
        out.push_back('\n');
        fwrite(out.c_str(), 1, out.size(), stdout);
        return 0;
    }
    init_roots();
    int m = n - k + 1;
    int maxv = n + 2;
    inv_table.assign(maxv + 1, 0);
    inv_table[1] = 1;
    for (int i = 2; i <= maxv; ++i) {
        inv_table[i] = (int)((long long)(MOD - MOD / i) * inv_table[MOD % i] % MOD);
    }
    vector<int> U(m);
    for (int i = 0; i < m; ++i) U[i] = inv_table[i + 1];
    vector<int> lnU = poly_ln(U, m);
    long long kk = k;
    vector<int> g(m);
    for (int i = 0; i < m; ++i) g[i] = (int)(lnU[i] * kk % MOD);
    vector<int> C = poly_exp(g, m);
    vector<int> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    int inv_fact_k = mod_pow(fact[k], MOD - 2);
    string out;
    out.reserve((size_t)(n + 1) * 10);
    char buf[16];
    for (int i = 0; i <= n; ++i) {
        int v = 0;
        if (i >= k) {
            v = (int)((long long)fact[i] * C[i - k] % MOD * inv_fact_k % MOD);
        }
        if (i) out.push_back(' ');
        int len = 0;
        if (v == 0) {
            buf[len++] = '0';
        } else {
            while (v > 0) {
                buf[len++] = (char)('0' + v % 10);
                v /= 10;
            }
        }
        while (len > 0) out.push_back(buf[--len]);
    }
    out.push_back('\n');
    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
