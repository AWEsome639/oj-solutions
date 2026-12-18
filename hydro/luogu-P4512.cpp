#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;
const int ROOT = 3;

int mod_pow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

int mod_inv(int a) { return mod_pow(a, MOD - 2); }

void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 1; len < n; len <<= 1) {
        int wlen = mod_pow(ROOT, (MOD - 1) / (2 * len));
        if (invert) wlen = mod_inv(wlen);
        for (int i = 0; i < n; i += 2 * len) {
            ll w = 1;
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + len] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + len] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int ninv = mod_inv(n);
        for (int i = 0; i < n; i++) {
            a[i] = (int)((ll)a[i] * ninv % MOD);
        }
    }
}

vector<int> multiply(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return vector<int>();
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; i++) {
        fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    }
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

// inverse of a modulo x^n, requires a[0] != 0
vector<int> poly_inv(const vector<int> &a, int n) {
    vector<int> r(1, mod_inv(a[0]));
    int s = 1;
    while (s < n) {
        int t = min(2 * s, n);
        int flen = min((int)a.size(), t);
        vector<int> f(a.begin(), a.begin() + flen);
        vector<int> nr = multiply(r, r);
        nr = multiply(nr, f);
        vector<int> res(t, 0);
        for (int i = 0; i < t; i++) {
            ll v = (i < (int)r.size()) ? 2LL * r[i] % MOD : 0;
            if (i < (int)nr.size()) v -= nr[i];
            v %= MOD;
            if (v < 0) v += MOD;
            res[i] = (int)v;
        }
        r.swap(res);
        s = t;
    }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> F(n + 1), G(m + 1);
    for (int i = 0; i <= n; i++) scanf("%d", &F[i]);
    for (int i = 0; i <= m; i++) scanf("%d", &G[i]);

    int k = n - m + 1;
    vector<int> Frev(k), Grev(k, 0);
    for (int i = 0; i < k; i++) Frev[i] = F[n - i];
    for (int i = 0; i < k && i <= m; i++) Grev[i] = G[m - i];

    vector<int> invG = poly_inv(Grev, k);
    vector<int> Qrev = multiply(Frev, invG);
    Qrev.resize(k);

    vector<int> Q(k);
    for (int i = 0; i < k; i++) Q[i] = Qrev[k - 1 - i];

    vector<int> QG = multiply(Q, G);
    vector<int> R(m);
    for (int i = 0; i < m; i++) {
        int val = F[i];
        if (i < (int)QG.size()) {
            val -= QG[i];
            if (val < 0) val += MOD;
        }
        R[i] = val;
    }

    for (int i = 0; i < k; i++) {
        if (i) printf(" ");
        printf("%d", Q[i]);
    }
    printf("\n");
    for (int i = 0; i < m; i++) {
        if (i) printf(" ");
        printf("%d", R[i]);
    }
    printf("\n");
    return 0;
}
