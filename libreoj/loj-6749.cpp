#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    static int p[13][13];
    for (int i = 0; i < n * (n - 1); ++i) {
        int x, y;
        ll pp, q;
        scanf("%d %d %lld %lld", &x, &y, &pp, &q);
        --x; --y;
        p[x][y] = (int)(pp % MOD * modpow(q % MOD, MOD - 2) % MOD);
    }
    int fullN = 1 << n;
    /* W[A][v] = probability that all edges u->v (u in A) are white */
    static int W[1 << 12][12];
    for (int v = 0; v < n; ++v) W[0][v] = 1;
    for (int A = 1; A < fullN; ++A) {
        int lb = A & -A;
        int u = 0;
        while ((1 << u) != lb) ++u;
        int pre = A ^ lb;
        for (int v = 0; v < n; ++v) {
            ll q = (1 - p[u][v] + MOD) % MOD;
            W[A][v] = (int)((ll)W[pre][v] * q % MOD);
        }
    }

    int m = n - 1;
    int M = 1 << m;
    int fullC = M - 1;
    vector<int> dp((size_t)M * M, 0), ndp((size_t)M * M, 0);
    ll ans = 0;

    /* layer 1: vertices with a black edge directly from 1 */
    static int prod[1 << 11];
    static int umask[1 << 11];
    int bits[12];
    int cnt = m;
    for (int i = 0; i < m; ++i) bits[i] = i + 1;
    int lim = 1 << cnt;
    prod[0] = 1; umask[0] = 0;
    static int lbidx[1 << 12];
    for (int mask = 1; mask < (1 << 12); ++mask) {
        int lb = mask & -mask;
        int b = 0;
        while ((1 << b) != lb) ++b;
        lbidx[mask] = b;
    }
    for (int mask = 1; mask < lim; ++mask) {
        int b = lbidx[mask & -mask];
        int prev = mask ^ (mask & -mask);
        prod[mask] = (int)((ll)prod[prev] * p[0][bits[b]] % MOD);
        umask[mask] = umask[prev] | (1 << (bits[b] - 1));
    }
    for (int mask = 1; mask < lim; ++mask) {
        int val = prod[mask];
        if (!val) continue;
        int U = umask[mask];
        if (U == fullC) ans = (ans + val) % MOD;
        else {
            int &cell = dp[U]; /* old=0 => index 0*M + U */
            cell += val;
            if (cell >= MOD) cell -= MOD;
        }
    }

    for (int t = 1; t < k; ++t) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int old = 0; old < M; ++old) {
            int remOld = fullC ^ old;
            for (int cur = remOld; ; cur = (cur - 1) & remOld) {
                int val = dp[(size_t)old * M + cur];
                if (val) {
                    int reached = old | cur;
                    int rem = fullC ^ reached;
                    if (rem) {
                        int oldFull = 1 | (old << 1);
                        int curFull = cur << 1;
                        int cnt2 = 0;
                        int bfull[12];
                        for (int b = 0; b < m; ++b)
                            if (rem >> b & 1) bfull[cnt2++] = b;
                        static int f[12];
                        for (int j = 0; j < cnt2; ++j) {
                            int v = bfull[j] + 1;
                            int stayOld = W[oldFull][v];
                            int joinCur = (1 - W[curFull][v] + MOD) % MOD;
                            f[j] = (int)((ll)stayOld * joinCur % MOD);
                        }
                        int lim2 = 1 << cnt2;
                        static int pr[1 << 11], um[1 << 11];
                        pr[0] = 1; um[0] = 0;
                        for (int mask = 1; mask < lim2; ++mask) {
                            int lb = mask & -mask;
                            int j = lbidx[lb];
                            int prev = mask ^ lb;
                            pr[mask] = (int)((ll)pr[prev] * f[j] % MOD);
                            um[mask] = um[prev] | (1 << bfull[j]);
                        }
                        int newOld = reached;
                        size_t base = (size_t)newOld * M;
                        for (int mask = 1; mask < lim2; ++mask) {
                            int prb = pr[mask];
                            if (!prb) continue;
                            int U = um[mask];
                            ll add = (ll)val * prb % MOD;
                            if (U == rem) ans = (ans + add) % MOD;
                            else {
                                int &cell = ndp[base + U];
                                cell = (cell + (int)add) % MOD;
                            }
                        }
                    }
                }
                if (cur == 0) break;
            }
        }
        dp.swap(ndp);
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
// Time: O(k * 4^(n-1) + 2^n * n^2), Memory: O(4^(n-1) + 2^n * n)
