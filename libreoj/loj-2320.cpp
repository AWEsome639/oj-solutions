#include <bits/stdc++.h>
using namespace std;

typedef long long lint;
const int mod = 998244353;
const int G = 3;

namespace poly {
    typedef vector<int> vec;

    int pw(int x, int y) {
        int r = 1;
        while (y) {
            if (y & 1) r = (lint)r * x % mod;
            x = (lint)x * x % mod;
            y >>= 1;
        }
        return r;
    }

    void ntt(vec &f, int n, int op) {
        f.resize(n);
        vector<int> r(n);
        for (int i = 1; i < n; i++) r[i] = (r[i >> 1] >> 1) | ((i & 1) ? (n >> 1) : 0);
        for (int i = 1; i < n; i++) if (i < r[i]) swap(f[i], f[r[i]]);
        for (int i = 1; i < n; i <<= 1) {
            int wn = pw(G, (mod - 1) / (i << 1));
            for (int j = 0; j < n; j += i << 1) {
                int w = 1;
                for (int k = 0; k < i; k++, w = (lint)w * wn % mod) {
                    int x = f[j + k], y = (lint)f[i + j + k] * w % mod;
                    f[j + k] = x + y >= mod ? x + y - mod : x + y;
                    f[i + j + k] = x - y < 0 ? x - y + mod : x - y;
                }
            }
        }
        if (op == -1) {
            reverse(f.begin() + 1, f.end());
            int iv = pw(n, mod - 2);
            for (int i = 0; i < n; i++) f[i] = (lint)f[i] * iv % mod;
        }
    }

    vec mul(vec a, vec b, int lim = -1) {
        int n = 1;
        int need = (int)a.size() + (int)b.size() - 1;
        while (n < need) n <<= 1;
        ntt(a, n, 1); ntt(b, n, 1);
        for (int i = 0; i < n; i++) a[i] = (lint)a[i] * b[i] % mod;
        ntt(a, n, -1);
        if (lim >= 0 && (int)a.size() > lim) a.resize(lim);
        return a;
    }

    void inv(const vec &f, vec &g, int n) {
        g.resize(n);
        if (n == 1) { g[0] = pw(f[0], mod - 2); return; }
        inv(f, g, (n + 1) >> 1);
        int lim = 1;
        while (lim < (n << 1)) lim <<= 1;
        vec x(lim, 0);
        for (int i = 0; i < n; i++) x[i] = i < (int)f.size() ? f[i] : 0;
        g.resize(lim);
        ntt(x, lim, 1); ntt(g, lim, 1);
        for (int i = 0; i < lim; i++)
            g[i] = (lint)g[i] * (2 - (lint)g[i] * x[i] % mod + mod) % mod;
        ntt(g, lim, -1);
        g.resize(n);
    }

    void ln(const vec &f, vec &g, int n) {
        vec x; inv(f, x, n);
        vec d(n, 0);
        for (int i = 0; i < n - 1; i++)
            d[i] = (i + 1 < (int)f.size()) ? (lint)f[i + 1] * (i + 1) % mod : 0;
        d = mul(d, x, n);
        g.resize(n); g[0] = 0;
        for (int i = 1; i < n; i++) g[i] = (lint)d[i - 1] * pw(i, mod - 2) % mod;
    }

    void exp(const vec &f, vec &g, int n) {
        g.resize(n);
        if (n == 1) { g[0] = 1; return; }
        vec h;
        exp(f, h, (n + 1) >> 1);
        vec lh; ln(h, lh, n);
        int lim = 1;
        while (lim < (n << 1)) lim <<= 1;
        vec x(lim, 0);
        for (int i = 0; i < n; i++) x[i] = (i < (int)f.size() ? f[i] : 0);
        for (int i = 0; i < n; i++) x[i] = (x[i] - lh[i] + mod) % mod;
        x[0] = (x[0] + 1) % mod;
        h.resize(lim); x.resize(lim);
        ntt(h, lim, 1); ntt(x, lim, 1);
        for (int i = 0; i < lim; i++) h[i] = (lint)h[i] * x[i] % mod;
        ntt(h, lim, -1);
        g.resize(n);
        for (int i = 0; i < n; i++) g[i] = h[i];
    }
}

using poly::vec;

int n, m;
vector<int> a;

vec prod(int l, int r) {
    if (l == r) {
        vec res(2);
        res[0] = 1;
        res[1] = (mod - a[l]) % mod;
        return res;
    }
    int mid = (l + r) >> 1;
    return poly::mul(prod(l, mid), prod(mid + 1, r), r - l + 2);
}

int main() {
    scanf("%d%d", &n, &m);
    a.resize(n);
    int prodA = 1;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        prodA = (lint)prodA * a[i] % mod;
    }
    if (n == 1) {
        printf("0\n");
        return 0;
    }

    // power sums: res[k] = sum_i a_i^k, from ln prod(1 - a_i x)
    vec P = prod(0, n - 1);
    vec lnP; poly::ln(P, lnP, n + 1);
    vec res(n, 0);
    res[0] = n % mod;
    for (int i = 1; i < n; i++) {
        res[i] = (lint)lnP[i] * i % mod;
        if (res[i]) res[i] = mod - res[i];
    }

    vec fac(n), ifac(n);
    fac[0] = 1;
    for (int i = 1; i < n; i++) fac[i] = (lint)fac[i - 1] * i % mod;
    ifac[n - 1] = poly::pw(fac[n - 1], mod - 2);
    for (int i = n - 2; i >= 0; i--) ifac[i] = (lint)ifac[i + 1] * (i + 1) % mod;

    // B(x) = sum (i+1)^m x^i / i! ; A(x) = sum (i+1)^{2m} x^i / i!
    vec B(n, 0), A(n, 0);
    for (int i = 0; i < n; i++) {
        int b = poly::pw(i + 1, m);
        B[i] = (lint)b * ifac[i] % mod;
        A[i] = (lint)b * b % mod * ifac[i] % mod;
    }

    vec lnB, invB;
    poly::ln(B, lnB, n);
    poly::inv(B, invB, n);

    vec ratio = poly::mul(A, invB, n); // A/B
    for (int i = 0; i < n; i++) ratio[i] = (lint)ratio[i] * res[i] % mod;
    for (int i = 0; i < n; i++) lnB[i] = (lint)lnB[i] * res[i] % mod;

    vec EB; poly::exp(lnB, EB, n); // prod_j B(a_j x)
    vec F = poly::mul(ratio, EB, n);

    int ans = (lint)F[n - 2] * fac[n - 2] % mod * prodA % mod;
    printf("%d\n", ans);
    return 0;
}
