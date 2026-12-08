// LOJ-151 多项式求立方根
// G^3 = F (mod x^{n+1}), mod 998244353, F[0] != 0
// 做法：NTT + 多项式求逆 + Newton 迭代
//   g_{new} = g * (2 + F / g^3) / 3 (mod x^{2k})
// 复杂度 O(n log^2 n)
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
const int MOD = 998244353, PRIMITIVE = 3;

static inline int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }

ll pw(ll a, ll b) {
    ll r = 1; a %= MOD;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}

void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = (int)pw(PRIMITIVE, (MOD - 1) / len);
        if (inv) wlen = (int)pw(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);
                a[i + j] = addmod(u, v);
                a[i + j + half] = u - v >= 0 ? u - v : u - v + MOD;
                w = w * wlen % MOD;
            }
        }
    }
    if (inv) {
        int ninv = (int)pw(n, MOD - 2);
        for (auto& x : a) x = (int)((ll)x * ninv % MOD);
    }
}

// 截断到 lim 项（不足补 0）
vector<int> mul(vector<int> a, vector<int> b, int lim) {
    if (a.empty() || b.empty() || lim <= 0) return vector<int>();
    int rs = (int)a.size() + (int)b.size() - 1;
    int need = min(rs, lim);
    int n = 1;
    while (n < rs) n <<= 1;
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

// f 的逆元，保留 n 项
vector<int> poly_inv(const vector<int>& f, int n) {
    vector<int> g(1, (int)pw(f[0], MOD - 2));
    int k = 1;
    while (k < n) {
        int k2 = min(2 * k, n);
        vector<int> fg = mul(vector<int>(f.begin(), f.begin() + min((int)f.size(), k2)), g, k2);
        fg.resize(k2, 0);
        for (auto& x : fg) x = x ? MOD - x : 0;   // -f*g
        fg[0] = addmod(fg[0], 2);                 // 2 - f*g
        g = mul(g, fg, k2);
        g.resize(k2, 0);
        k = k2;
    }
    return g;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int len = n + 1;
    vector<int> F(len);
    for (int i = 0; i < len; i++) scanf("%d", &F[i]);

    const ll EXP_ROOT = (2LL * MOD - 1) / 3;   // 665496235 : a^EXP_ROOT 是 a 的立方根
    const ll INV3 = 332748118;                 // 3^{-1} mod p

    vector<int> g(1, (int)pw(F[0], EXP_ROOT));
    int k = 1;
    while (k < len) {
        int k2 = min(2 * k, len);
        vector<int> g3 = mul(g, g, k2);
        g3 = mul(g3, g, k2);
        g3.resize(k2, 0);
        vector<int> gi = poly_inv(g3, k2);         // 1/g^3
        vector<int> t = mul(F, gi, k2);            // F/g^3
        t.resize(k2, 0);
        t[0] = addmod(t[0], 2);                    // 2 + F/g^3
        for (auto& x : t) x = (int)(x * INV3 % MOD);
        g = mul(g, t, k2);
        g.resize(k2, 0);
        k = k2;
    }
    for (int i = 0; i < len; i++) printf("%d%c", g[i], i + 1 == len ? '\n' : ' ');
    return 0;
}
