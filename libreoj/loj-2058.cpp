// LOJ 2058 「TJOI / HEOI2016」求和
// ans = sum_{i=0}^n sum_{j=0}^i S(i,j) 2^j j!
// 记 P_j = sum_{i=j}^n S(i,j)，由 S(i,j) = S(i+1,j+1) - j*S(i,j+1) 对 i=j..n 求和得
//   P_j = S(n+1,j+1) - j*P_{j+1},  P_n = 1
// 于是 ans = sum_j 2^j j! P_j。只需一行第二类斯特林数 S(n+1,k)，可卷积 O(n log n)：
//   S(N,k) = sum_{i=0}^k (-1)^i/i! * (k-i)^N/(k-i)!
// 模 998244353，NTT。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353, G = 3;

static int modpw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return (int)r;
}
static void ntt(vector<int> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = modpw(G, (MOD - 1) / len);
        if (inv) w = modpw(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            ll cur = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j], v = (int)(cur * a[i + j + half] % MOD);
                int s = u + v; if (s >= MOD) s -= MOD;
                int d = u - v; if (d < 0) d += MOD;
                a[i + j] = s; a[i + j + half] = d;
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int ni = modpw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ni % MOD);
    }
}
int main() {
    int n;
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    int N = n + 1; // 需要 S(N, k), k=1..n+1
    vector<int> fact(n + 2), invfact(n + 2);
    fact[0] = 1;
    for (int i = 1; i <= n + 1; i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[n + 1] = modpw(fact[n + 1], MOD - 2);
    for (int i = n + 1; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    // f[i] = (-1)^i / i! ，g[m] = m^N / m!
    int L = 1; while (L < 2 * (n + 1)) L <<= 1;
    vector<int> f(L, 0), g(L, 0);
    for (int i = 0; i <= n; i++) f[i] = (i & 1) ? (MOD - invfact[i]) : invfact[i];
    for (int m = 0; m <= n; m++) g[m] = (int)((ll)modpw(m, N) * invfact[m] % MOD);
    ntt(f, false); ntt(g, false);
    for (int i = 0; i < L; i++) f[i] = (int)((ll)f[i] * g[i] % MOD);
    ntt(f, true);
    // f[k] = S(N,k)
    vector<int> P(n + 1);
    P[n] = 1; // S(n+1,n+1)
    for (int j = n - 1; j >= 0; j--) {
        P[j] = (int)((f[j + 1] - (ll)j * P[j + 1]) % MOD);
        if (P[j] < 0) P[j] += MOD;
    }
    ll ans = 0, p2 = 1;
    for (int j = 0; j <= n; j++) {
        ans = (ans + p2 * fact[j] % MOD * P[j]) % MOD;
        p2 = p2 * 2 % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
