#include <bits/stdc++.h>
using namespace std;

/*  bzoj 3625 / Codeforces 438E  The Child and Binary Tree
 *
 *  F(x) = 1 + C(x) * F(x)^2          (C(x) = sum_{c in set} x^c)
 *  => F = 2 / (1 + sqrt(1 - 4C))     (mod x^{m+1})
 *  NTT + polynomial inverse + polynomial square root, O(m log m).
 */

static const int MOD = 998244353;
static const int ROOT = 3;

static int fpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

static vector<int> g_root[21];   /* g_root[e][i] = w_e^i, w_e = primitive 2^e-th root */

static void ensure_root(int e) {
    if (!g_root[e].empty()) return;
    int n = 1 << e;
    g_root[e].resize(n);
    g_root[e][0] = 1;
    int w = fpow(ROOT, (MOD - 1) / n);
    for (int i = 1; i < n; i++)
        g_root[e][i] = (int)((long long)g_root[e][i - 1] * w % MOD);
}

static void ntt(vector<int> &a, int n, bool inv) {
    int e = 0;
    while ((1 << e) < n) e++;
    ensure_root(e);
    const vector<int> &R = g_root[e];
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) { j ^= bit; bit >>= 1; }
        j ^= bit;
        if (i < j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        int step = n / len;
        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < half; j++) {
                int idx = j * step;
                int wj = inv ? R[(n - idx) & (n - 1)] : R[idx];
                int u = a[i + j];
                int v = (int)((long long)wj * a[i + j + half] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
            }
        }
    }
    if (inv) {
        int ni = fpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((long long)a[i] * ni % MOD);
    }
}

static vector<int> poly_mul(const vector<int> &a, const vector<int> &b, int need) {
    int la = (int)a.size(), lb = (int)b.size();
    if (la == 0 || lb == 0) return vector<int>();
    int full = la + lb - 1;
    int take = (need > 0 && need < full) ? need : full;
    if (min(la, lb) <= 32) {
        vector<int> r(take, 0);
        for (int i = 0; i < la && i < take; i++) {
            if (a[i] == 0) continue;
            int jmax = min(lb, take - i);
            for (int j = 0; j < jmax; j++) {
                if (b[j] == 0) continue;
                r[i + j] = (int)((r[i + j] + (long long)a[i] * b[j]) % MOD);
            }
        }
        return r;
    }
    int sz = 1;
    while (sz < la + lb - 1) sz <<= 1;
    vector<int> A(a), B(b);
    A.resize(sz, 0); B.resize(sz, 0);
    ntt(A, sz, false); ntt(B, sz, false);
    for (int i = 0; i < sz; i++) A[i] = (int)((long long)A[i] * B[i] % MOD);
    ntt(A, sz, true);
    A.resize(take);
    return A;
}

/* 1/a mod x^n, requires a[0] != 0 */
static vector<int> poly_inv(const vector<int> &a, int n) {
    vector<int> b(1, fpow(a[0], MOD - 2));
    int have = 1;
    while (have < n) {
        int k = min(have * 2, n);
        int need = k + have - 1;
        int sz = 1;
        while (sz < need) sz <<= 1;
        vector<int> A(sz, 0), B(sz, 0);
        for (int i = 0; i < k && i < (int)a.size(); i++) A[i] = a[i];
        for (int i = 0; i < have; i++) B[i] = b[i];
        ntt(A, sz, false);
        ntt(B, sz, false);
        for (int i = 0; i < sz; i++) A[i] = (int)((long long)A[i] * B[i] % MOD);
        ntt(A, sz, true);                     /* A = a*b */
        for (int i = 0; i < k; i++) A[i] = (A[i] == 0 ? 0 : MOD - A[i]);
        A[0] = (A[0] + 2) % MOD;              /* 2 - a*b */
        for (int i = k; i < sz; i++) A[i] = 0;
        ntt(A, sz, false);
        for (int i = 0; i < sz; i++) A[i] = (int)((long long)A[i] * B[i] % MOD);
        ntt(A, sz, true);                     /* b*(2-a*b) */
        b.resize(k);
        for (int i = 0; i < k; i++) b[i] = A[i];
        have = k;
    }
    b.resize(n);
    return b;
}

/* sqrt(a) mod x^n, requires a[0] == 1 */
static vector<int> poly_sqrt(const vector<int> &a, int n) {
    const long long inv2 = (MOD + 1) / 2;
    vector<int> b(1, 1);
    int have = 1;
    while (have < n) {
        int k = min(have * 2, n);
        vector<int> bi = poly_inv(b, k);
        vector<int> at(k, 0);
        for (int i = 0; i < k && i < (int)a.size(); i++) at[i] = a[i];
        vector<int> t = poly_mul(at, bi, k);
        t.resize(k, 0);
        b.resize(k, 0);
        for (int i = 0; i < k; i++)
            b[i] = (int)(((long long)b[i] + t[i]) % MOD * inv2 % MOD);
        have = k;
    }
    b.resize(n);
    return b;
}

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> has(m + 1, 0);
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        if (c <= m) has[c] = 1;
    }
    int len = m + 1;
    vector<int> A(len, 0);
    A[0] = 1;
    for (int i = 1; i < len; i++)
        if (has[i]) A[i] = MOD - 4;          /* 1 - 4*C(x) */
    vector<int> H = poly_sqrt(A, len);       /* sqrt(1-4C) */
    vector<int> S(len);
    for (int i = 0; i < len; i++) S[i] = H[i];
    S[0] = (S[0] + 1) % MOD;                 /* 1 + sqrt(1-4C) */
    vector<int> F = poly_inv(S, len);
    string out;
    out.reserve((size_t)m * 8);
    for (int i = 1; i <= m; i++) {
        int v = (int)((long long)F[i] * 2 % MOD);
        out += to_string(v);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
