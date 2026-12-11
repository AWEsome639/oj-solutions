// bzoj#P3456 Urban Planning (BZOJ 3456 / Luogu P4841)
//
// Count labelled simple connected graphs on n vertices modulo p,
// p = 1004535809 = 479 * 2^21 + 1 (NTT friendly).
//
// Let g[n] = 2^(n(n-1)/2) be the number of labelled simple graphs on n
// vertices.  With exponential generating functions
//     G(x) = sum g[n] x^n / n!   and   C(x) = sum c[n] x^n / n!,
// the decomposition of a graph into connected components gives
//     G(x) = exp(C(x)),  hence  C(x) = log G(x).
//
// So c[n] = n! * [x^n] log G(x).  We compute log G = integral(G'/G):
//   1) polynomial inverse of G (Newton iteration, 3 NTTs per step),
//   2) multiply G' by the inverse (one convolution at size <= 2^18),
//   3) integrate coefficient-wise: answer = [x^(n-1)](G'/G) * (n-1)!.
//
// All arithmetic is modulo p, no floating point at all.
// Complexity O(n log n) time, O(n) memory.

#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int MOD = 1004535809;   // 479 * 2^21 + 1
static const int PRIMITIVE_ROOT = 3;

static int mod_pow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

static void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = mod_pow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = mod_pow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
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
        int ninv = mod_pow(n, MOD - 2);
        for (int i = 0; i < n; ++i)
            a[i] = (int)((long long)a[i] * ninv % MOD);
    }
}

// Inverse of a power series a with a[0] != 0, truncated to n terms.
static vector<int> poly_inverse(const vector<int> &a, int n) {
    vector<int> b(1, mod_pow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int m2 = min(m << 1, n);
        int sz = 1;
        while (sz < (m2 << 1)) sz <<= 1;
        vector<int> fa(sz, 0), fb(sz, 0);
        for (int i = 0; i < m2 && i < (int)a.size(); ++i) fa[i] = a[i];
        for (int i = 0; i < m; ++i) fb[i] = b[i];
        ntt(fa, false);
        ntt(fb, false);
        for (int i = 0; i < sz; ++i) {
            int t = (int)((long long)fa[i] * fb[i] % MOD);
            int v = 2 - t;
            if (v < 0) v += MOD;
            fb[i] = (int)((long long)fb[i] * v % MOD);
        }
        ntt(fb, true);
        b.resize(m2);
        for (int i = 0; i < m2; ++i) b[i] = fb[i];
        m = m2;
    }
    return b;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) {
        // Not expected by the statement (n >= 1); empty graph is connected
        // by the EGF convention G(0) = exp(C(0)) = 1.
        printf("1\n");
        return 0;
    }

    // factorials and modular inverses of 1..n
    vector<int> fact(n + 1, 1), inv(n + 1, 0);
    for (int i = 1; i <= n; ++i) fact[i] = (int)((long long)fact[i - 1] * i % MOD);
    inv[1] = 1;
    for (int i = 2; i <= n; ++i)
        inv[i] = (int)(MOD - (long long)(MOD / i) * inv[MOD % i] % MOD);

    // G[k] = g[k] / k!  with g[0] = 1, g[k] = g[k-1] * 2^(k-1)
    vector<int> G(n + 1, 1);
    long long pow2 = 1;
    for (int k = 1; k <= n; ++k) {
        G[k] = (int)((long long)G[k - 1] * pow2 % MOD * inv[k] % MOD);
        pow2 = pow2 * 2 % MOD;
    }

    // Q = G' / G, truncated to n coefficients (indices 0..n-1)
    vector<int> invG = poly_inverse(G, n + 1);
    vector<int> dg(n, 0);
    for (int i = 0; i + 1 <= n; ++i)
        dg[i] = (int)((long long)G[i + 1] * (i + 1) % MOD);

    int sz = 1;
    while (sz < (int)dg.size() + (int)invG.size() - 1) sz <<= 1;
    vector<int> fa(sz, 0), fb(sz, 0);
    for (int i = 0; i < (int)dg.size(); ++i) fa[i] = dg[i];
    for (int i = 0; i < (int)invG.size(); ++i) fb[i] = invG[i];
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; ++i)
        fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);

    // c[n] = n! * [x^n] log G = (n-1)! * [x^(n-1)](G'/G)
    int ans = (int)((long long)fa[n - 1] * fact[n - 1] % MOD);
    printf("%d\n", ans);
    return 0;
}
