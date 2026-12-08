#include <cstdio>

typedef long long ll;
static const ll INF = (ll)4e18;

static int n, m, K, e;
static int eu[505], ev[505], ew[505];
static int bad[105][25];
static ll cst[105][105], dp[105];
static bool ok[25];
static ll f[25][25];

int main(){
    if (scanf("%d %d %d %d", &n, &m, &K, &e) != 4) return 0;
    for (int i = 0; i < e; i++) scanf("%d %d %d", &eu[i], &ev[i], &ew[i]);
    int d;
    scanf("%d", &d);
    for (int i = 0; i < d; i++) {
        int P, a, b;
        scanf("%d %d %d", &P, &a, &b);
        for (int x = a; x <= b; x++) bad[x][P] = 1;
    }
    for (int a = 1; a <= n; a++) {
        for (int v = 1; v <= m; v++) ok[v] = true;
        for (int b = a; b <= n; b++) {
            for (int v = 1; v <= m; v++) if (bad[b][v]) ok[v] = false;
            for (int i = 1; i <= m; i++)
                for (int j = 1; j <= m; j++) f[i][j] = (i == j) ? 0 : INF;
            for (int i = 0; i < e; i++) {
                if (!ok[eu[i]] || !ok[ev[i]]) continue;
                int u = eu[i], v = ev[i];
                ll w = ew[i];
                if (w < f[u][v]) { f[u][v] = w; f[v][u] = w; }
            }
            for (int k2 = 1; k2 <= m; k2++) {
                if (!ok[k2]) continue;
                for (int i = 1; i <= m; i++) {
                    if (!ok[i] || f[i][k2] >= INF) continue;
                    for (int j = 1; j <= m; j++) {
                        if (!ok[j] || f[k2][j] >= INF) continue;
                        ll v2 = f[i][k2] + f[k2][j];
                        if (v2 < f[i][j]) f[i][j] = v2;
                    }
                }
            }
            cst[a][b] = f[1][m];
        }
    }
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i] = INF;
        for (int j = 0; j < i; j++) {
            if (cst[j + 1][i] >= INF || dp[j] >= INF) continue;
            ll v = dp[j] + cst[j + 1][i] * (ll)(i - j) + (j == 0 ? 0 : (ll)K);
            if (v < dp[i]) dp[i] = v;
        }
    }
    printf("%lld\n", dp[n]);
    return 0;
}
