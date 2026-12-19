#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MOD = 167772161;
static const int G = 3;

static int mpow(int a, long long e) {
    long long r = 1, b = a;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static int ceil_pow2(unsigned n) {
    int x = 0;
    while ((1u << x) < n) ++x;
    return x;
}

static int sum_e[30], sum_ie[30];

static void init_ntt(void) {
    int cnt2 = 0;
    int m = MOD - 1;
    while ((m & 1) == 0) { m >>= 1; ++cnt2; }
    int e = mpow(G, m);
    int ie = mpow(e, MOD - 2);
    int es[30], ies[30];
    for (int i = cnt2; i >= 2; --i) {
        es[i - 2] = e;
        ies[i - 2] = ie;
        e = (int)((ll)e * e % MOD);
        ie = (int)((ll)ie * ie % MOD);
    }
    int now = 1;
    for (int i = 0; i <= cnt2 - 2; ++i) {
        sum_e[i] = (int)((ll)es[i] * now % MOD);
        now = (int)((ll)now * ies[i] % MOD);
    }
    now = 1;
    for (int i = 0; i <= cnt2 - 2; ++i) {
        sum_ie[i] = (int)((ll)ies[i] * now % MOD);
        now = (int)((ll)now * es[i] % MOD);
    }
}

// number of trailing zeros of the bitwise complement of s
static int ctz_not(unsigned s) {
    unsigned t = ~s;
    int idx = 0;
    while ((t & 1u) == 0) { t >>= 1; ++idx; }
    return idx;
}

static void butterfly(vector<int>& a) {
    int n = (int)a.size();
    int h = ceil_pow2((unsigned)n);
    for (int ph = 1; ph <= h; ++ph) {
        int w = 1 << (ph - 1);
        int p = 1 << (h - ph);
        int now = 1;
        for (int s = 0; s < w; ++s) {
            int offset = s << (h - ph + 1);
            for (int i = 0; i < p; ++i) {
                int l = a[i + offset];
                int r = (int)((ll)a[i + offset + p] * now % MOD);
                int x = l + r;
                if (x >= MOD) x -= MOD;
                int y = l - r;
                if (y < 0) y += MOD;
                a[i + offset] = x;
                a[i + offset + p] = y;
            }
            now = (int)((ll)now * sum_e[ctz_not((unsigned)s)] % MOD);
        }
    }
}

static void butterfly_inv(vector<int>& a) {
    int n = (int)a.size();
    int h = ceil_pow2((unsigned)n);
    for (int ph = h; ph >= 1; --ph) {
        int w = 1 << (ph - 1);
        int p = 1 << (h - ph);
        int inow = 1;
        for (int s = 0; s < w; ++s) {
            int offset = s << (h - ph + 1);
            for (int i = 0; i < p; ++i) {
                int l = a[i + offset];
                int r = a[i + offset + p];
                int x = l + r;
                if (x >= MOD) x -= MOD;
                int y = l - r;
                if (y < 0) y += MOD;
                a[i + offset] = x;
                a[i + offset + p] = (int)((ll)y * inow % MOD);
            }
            inow = (int)((ll)inow * sum_ie[ctz_not((unsigned)s)] % MOD);
        }
    }
}

static vector<int> convolution(const vector<int>& a, const vector<int>& b) {
    int na = (int)a.size(), nb = (int)b.size();
    if (na == 0 || nb == 0) return vector<int>();
    if (na <= 32 || nb <= 32) {
        vector<int> c(na + nb - 1, 0);
        for (int i = 0; i < na; ++i) {
            if (a[i] == 0) continue;
            for (int j = 0; j < nb; ++j) {
                c[i + j] = (int)((c[i + j] + (ll)a[i] * b[j]) % MOD);
            }
        }
        return c;
    }
    int need = na + nb - 1;
    int sz = 1;
    while (sz < need) sz <<= 1;
    vector<int> fa(sz, 0), fb(sz, 0);
    memcpy(fa.data(), a.data(), (size_t)na * sizeof(int));
    memcpy(fb.data(), b.data(), (size_t)nb * sizeof(int));
    butterfly(fa);
    butterfly(fb);
    for (int i = 0; i < sz; ++i) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    butterfly_inv(fa);
    int invsz = mpow(sz, MOD - 2);
    fa.resize(need);
    for (int i = 0; i < need; ++i) fa[i] = (int)((ll)fa[i] * invsz % MOD);
    return fa;
}

static vector<int> fact, invfact;

// coefficients of a(x + c), where a has degree m
static vector<int> taylor_shift(const vector<int>& a, int c) {
    int m = (int)a.size() - 1;
    if (m <= 0) return a;
    vector<int> ar(m + 1), b(m + 1);
    for (int j = 0; j <= m; ++j) ar[m - j] = (int)((ll)a[j] * fact[j] % MOD);
    ll cp = 1;
    for (int k = 0; k <= m; ++k) {
        b[k] = (int)(cp * invfact[k] % MOD);
        cp = cp * c % MOD;
    }
    vector<int> d = convolution(ar, b);
    vector<int> res(m + 1);
    for (int i = 0; i <= m; ++i) res[i] = (int)((ll)d[m - i] * invfact[i] % MOD);
    return res;
}

// coefficients of prod_{i=0}^{n-1} (x + i)
static vector<int> solve(int n) {
    if (n <= 0) return vector<int>(1, 1);
    if (n & 1) {
        vector<int> a = solve(n - 1);
        int c = n - 1;
        int d = (int)a.size() - 1;
        a.push_back(0);
        for (int i = d + 1; i >= 1; --i) {
            a[i] = (int)(((ll)a[i] * c + a[i - 1]) % MOD);
        }
        a[0] = (int)((ll)a[0] * c % MOD);
        return a;
    }
    int h = n >> 1;
    vector<int> A = solve(h);
    vector<int> B = taylor_shift(A, h);
    return convolution(A, B);
}

static char obuf[1 << 23];
static int olen = 0;

static void wnum(int v) {
    char tmp[12];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) { tmp[t++] = (char)('0' + v % 10); v /= 10; }
    while (t > 0) obuf[olen++] = tmp[--t];
}

int main(void) {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("1\n"); return 0; }

    init_ntt();
    fact.assign(n + 2, 1);
    invfact.assign(n + 2, 1);
    for (int i = 1; i <= n + 1; ++i) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[n + 1] = mpow(fact[n + 1], MOD - 2);
    for (int i = n + 1; i >= 1; --i) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    vector<int> res = solve(n);
    res.resize(n + 1, 0);

    for (int i = 0; i <= n; ++i) {
        if (i) obuf[olen++] = ' ';
        wnum(res[i]);
    }
    obuf[olen++] = '\n';
    fwrite(obuf, 1, (size_t)olen, stdout);
    return 0;
}
