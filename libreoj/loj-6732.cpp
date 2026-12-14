#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353, G = 3;

int modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len);
        if (inv) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + half] * w % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (inv) {
        int invn = modpow(n, MOD - 2);
        for (int &x : a) x = (int)((long long)x * invn % MOD);
    }
}

vector<int> conv(const vector<int> &a, const vector<int> &b) {
    if (a.empty() || b.empty()) return {};
    if (min(a.size(), b.size()) <= 32) {
        vector<int> c(a.size() + b.size() - 1, 0);
        for (size_t i = 0; i < a.size(); i++) {
            long long ai = a[i];
            for (size_t j = 0; j < b.size(); j++) {
                c[i + j] = (c[i + j] + ai * b[j]) % MOD;
            }
        }
        return c;
    }
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    vector<int> fa(n, 0), fb(n, 0);
    for (size_t i = 0; i < a.size(); i++) fa[i] = a[i];
    for (size_t i = 0; i < b.size(); i++) fb[i] = b[i];
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

vector<int> build(const vector<int> &s, int l, int r) {
    if (l + 1 == r) {
        vector<int> p(2);
        p[0] = 1;
        p[1] = (MOD - s[l]) % MOD;
        return p;
    }
    int m = (l + r) >> 1;
    return conv(build(s, l, m), build(s, m, r));
}

vector<int> polyInv(const vector<int> &a, int n) {
    vector<int> res(1, modpow(a[0], MOD - 2));
    int cur = 1;
    while (cur < n) {
        int m = min(cur << 1, n);
        vector<int> f(min((int)a.size(), m));
        for (int i = 0; i < (int)f.size(); i++) f[i] = a[i];
        vector<int> prod = conv(f, res);
        prod.resize(m, 0);
        for (int i = 0; i < m; i++) prod[i] = prod[i] ? MOD - prod[i] : 0;
        prod[0] += 2; if (prod[0] >= MOD) prod[0] -= MOD;
        vector<int> nr = conv(res, prod);
        nr.resize(m);
        res.swap(nr);
        cur = m;
    }
    res.resize(n);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    int k;
    if (!(cin >> n >> k)) return 0;
    vector<int> s(k);
    long long prod = 1;
    for (int i = 0; i < k; i++) {
        long long x;
        cin >> x;
        s[i] = (int)(x % MOD);
        prod = prod * s[i] % MOD;
    }
    if (k <= 1) {
        cout << 1 << "\n";
        return 0;
    }
    int D = k - 2;
    vector<int> P = build(s, 0, k);
    vector<int> invP = polyInv(P, D + 1);
    vector<int> F = conv(invP, invP);
    long long coeff = (D < (int)F.size()) ? F[D] : 0;
    long long fact = 1;
    for (int i = 2; i <= D; i++) fact = fact * i % MOD;
    long long ans = fact * prod % MOD * coeff % MOD;
    cout << ans << "\n";
    return 0;
}
