#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int MAXN = 1 << 18;
static const int MAXR = 19;
static int fa[MAXN * MAXR];
static int fb[MAXN * MAXR];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (m == 0) { printf("0\n"); return 0; }
    static int neigh[18];
    for (int i = 0; i < m; ++i) {
        int a, b; scanf("%d %d", &a, &b); --a; --b;
        neigh[a] |= 1 << b;
        neigh[b] |= 1 << a;
    }
    int N = 1 << n;
    int R = n + 1;
    static unsigned char pops[MAXN];
    static unsigned char lowIdx[MAXN];
    for (int v = 0; v < n; ++v) lowIdx[1 << v] = (unsigned char)v;
    for (int i = 1; i < N; ++i) pops[i] = (unsigned char)(pops[i >> 1] + (i & 1));
    static unsigned char indep[MAXN];
    indep[0] = 1;
    for (int mask = 1; mask < N; ++mask) {
        int lsb = mask & (-mask);
        int v = lowIdx[lsb];
        int rest = mask ^ lsb;
        indep[mask] = (unsigned char)(indep[rest] && ((neigh[v] & rest) == 0));
    }
    for (int mask = 0; mask < N; ++mask) {
        int r = pops[mask];
        int val = (mask == 0) ? 1 : (indep[mask] ? 1 : 0);
        fa[mask * R + r] = val;
    }
    // subset zeta transform over masks, vector length R per mask
    for (int bit = 0; bit < n; ++bit) {
        int step = 1 << bit;
        for (int base = 0; base < N; base += step << 1) {
            for (int off = 0; off < step; ++off) {
                int mi = base + step + off;
                int *a = &fa[mi * R];
                const int *b = &fa[(mi - step) * R];
                for (int r = 0; r < R; ++r) {
                    int x = a[r] + b[r];
                    if (x >= MOD) x -= MOD;
                    a[r] = x;
                }
            }
        }
    }
    // For each mask, formal inverse of polynomial P_mask(x) = sum_r fa[r] x^r with constant term 1
    for (int mask = 0; mask < N; ++mask) {
        const int *f = &fa[mask * R];
        int *g = &fb[mask * R];
        g[0] = 1;
        int maxr = pops[mask];
        for (int i = 1; i <= n; ++i) {
            int sum = 0;
            int lim = i < maxr ? i : maxr;
            for (int j = 1; j <= lim; ++j) {
                int prod = (int)((ll)f[j] * g[i - j] % MOD);
                sum += prod;
                if (sum >= MOD) sum -= MOD;
            }
            g[i] = (sum == 0) ? 0 : (MOD - sum);
        }
    }
    // Mobius inversion over masks
    for (int bit = 0; bit < n; ++bit) {
        int step = 1 << bit;
        for (int base = 0; base < N; base += step << 1) {
            for (int off = 0; off < step; ++off) {
                int mi = base + step + off;
                int *a = &fb[mi * R];
                const int *b = &fb[(mi - step) * R];
                for (int r = 0; r < R; ++r) {
                    int x = a[r] - b[r];
                    if (x < 0) x += MOD;
                    a[r] = x;
                }
            }
        }
    }
    ll H = fb[(N - 1) * R + n];
    if (n & 1) H = (MOD - H) % MOD;
    ll ans = H * (m % MOD) % MOD * ((MOD + 1) / 2) % MOD;
    printf("%lld\n", ans);
    return 0;
}
