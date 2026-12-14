#include <bits/stdc++.h>
// 2409: power sums s_k = sum a_i^k mod 998244353, k=1..n, XOR them
using namespace std;

static const int MOD = 998244353;
static const int G = 3;

int modpow(int a, int e) {
    long long r = 1, b = a;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + len / 2] % MOD);
                a[i + j] = u + v >= MOD ? u + v - MOD : u + v;
                a[i + j + len / 2] = u - v < 0 ? u - v + MOD : u - v;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int ninv = modpow(n, MOD - 2);
        for (int& x : a) x = (int)((long long)x * ninv % MOD);
    }
}

vector<int> multiply(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return vector<int>();
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++)
        a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> b(1, modpow(a[0], MOD - 2));
    int k = 1;
    while (k < n) {
        int nk = min(2 * k, n);
        vector<int> ac(a.begin(), a.begin() + min((int)a.size(), nk));
        vector<int> c = multiply(ac, b);
        c.resize(nk);
        for (int i = 0; i < nk; i++) c[i] = c[i] == 0 ? 0 : MOD - c[i];
        c[0] = (c[0] + 2) % MOD;
        b = multiply(b, c);
        b.resize(nk);
        k = nk;
    }
    return b;
}

vector<int> prod(int l, int r, const vector<int>& a) {
    if (l == r) {
        int v = a[l] % MOD;
        return vector<int>{1, v == 0 ? 0 : MOD - v};
    }
    int mid = (l + r) >> 1;
    vector<int> L = prod(l, mid, a);
    vector<int> R = prod(mid + 1, r, a);
    return multiply(L, R);
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            long long x;
            scanf("%lld", &x);
            a[i] = (int)(x % MOD);
        }
        vector<int> P = prod(0, n - 1, a);
        // P'(x), keep the leading coefficient P[n]
        vector<int> pd(n, 0);
        for (int i = 0; i < n; i++) {
            if (i + 1 < (int)P.size())
                pd[i] = (int)((long long)(i + 1) * P[i + 1] % MOD);
        }
        P.resize(n);
        vector<int> invP = poly_inv(P, n);
        vector<int> Q = multiply(pd, invP);
        Q.resize(n);
        long long ans = 0;
        for (int k = 1; k <= n; k++) {
            int sk = (Q[k - 1] == 0 ? 0 : MOD - Q[k - 1]);
            ans ^= sk;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
