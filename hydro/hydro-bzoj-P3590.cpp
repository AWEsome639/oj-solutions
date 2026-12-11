// BZOJ P3590 / SNOI2013 Quare
// Minimum weight spanning subgraph that stays connected after any one
// chosen edge is removed (2-edge-connected spanning subgraph).
// Subset DP on an ear decomposition: a 2-edge-connected graph is built
// from one vertex by repeatedly attaching a chain through new vertices
// with two distinct edges to the current 2-edge-connected part.
// Complexity O(3^n * n^2), n <= 12.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll INF = (ll)1 << 60;

static int n, m;
static ll w[13][13];   // cheapest edge between i and j
static ll u[13][13];   // second cheapest distinct edge between i and j
static ll mn[13][1 << 12]; // cheapest edge from vertex i to a vertex set
static ll sn[13][1 << 12]; // two distinct cheapest edges from i to a set
static ll g[13][13][1 << 12]; // cheapest chain on a set with fixed ends
static ll f[1 << 12];  // cheapest 2-edge-connected subgraph on a set

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d%d", &n, &m);
        int full = 1 << n;
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= n; ++j) {
                w[i][j] = INF;
                u[i][j] = INF;
            }
        for (int i = 1; i <= n; ++i) {
            w[i][i] = 0;
            u[i][i] = 0;
        }
        for (int e = 0; e < m; ++e) {
            int x, y;
            ll c;
            scanf("%d%d%lld", &x, &y, &c);
            if (c < w[x][y]) {
                u[x][y] = u[y][x] = w[x][y];
                w[x][y] = w[y][x] = c;
            } else if (c < u[x][y]) {
                u[x][y] = u[y][x] = c;
            }
        }

        // mn[i][mask], sn[i][mask]
        for (int i = 1; i <= n; ++i) {
            mn[i][0] = sn[i][0] = INF;
            for (int mask = 1; mask < full; ++mask) {
                ll best = INF, second = INF;
                for (int x = 1; x <= n; ++x) {
                    if (!(mask & (1 << (x - 1)))) continue;
                    ll c = w[i][x];
                    if (c < best) {
                        second = min(best, u[i][x]);
                        best = c;
                    } else {
                        second = min(second, c);
                    }
                }
                mn[i][mask] = best;
                sn[i][mask] = second;
            }
        }

        // g[x][y][mask]: cheapest simple chain covering mask, ends x and y
        for (int x = 1; x <= n; ++x)
            for (int y = 1; y <= n; ++y)
                for (int mask = 0; mask < full; ++mask)
                    g[x][y][mask] = INF;
        for (int i = 1; i <= n; ++i) g[i][i][1 << (i - 1)] = 0;
        for (int mask = 1; mask < full; ++mask) {
            for (int x = 1; x <= n; ++x) {
                if (!(mask & (1 << (x - 1)))) continue;
                for (int y = 1; y <= n; ++y) {
                    if (!(mask & (1 << (y - 1)))) continue;
                    ll cur = g[x][y][mask];
                    if (cur >= INF) continue;
                    for (int z = 1; z <= n; ++z) {
                        if (mask & (1 << (z - 1))) continue;
                        ll cand = cur + w[y][z];
                        int nm = mask | (1 << (z - 1));
                        if (cand < g[x][z][nm]) g[x][z][nm] = cand;
                    }
                }
            }
        }

        for (int mask = 1; mask < full; ++mask) f[mask] = INF;
        for (int i = 1; i <= n; ++i) f[1 << (i - 1)] = 0;

        for (int s = 1; s < full; ++s) {
            if (f[s] >= INF) continue;
            int comp = (full - 1) ^ s;
            for (int j = comp; j; j = (j - 1) & comp) {
                ll add = INF;
                for (int x = 1; x <= n; ++x) {
                    if (!(j & (1 << (x - 1)))) continue;
                    for (int y = 1; y <= n; ++y) {
                        if (!(j & (1 << (y - 1)))) continue;
                        ll cur = g[x][y][j];
                        if (cur >= INF) continue;
                        ll t = cur + mn[x][s];
                        if (x == y) {
                            t += sn[x][s];
                        } else {
                            t += mn[y][s];
                        }
                        if (t < add) add = t;
                    }
                }
                if (add < INF && f[s] + add < f[s | j]) f[s | j] = f[s] + add;
            }
        }

        ll ans = f[full - 1];
        if (ans >= INF) puts("impossible");
        else printf("%lld\n", ans);
    }
    return 0;
}
