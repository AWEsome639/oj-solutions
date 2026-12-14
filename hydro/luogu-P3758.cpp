#include <bits/stdc++.h>
using namespace std;

const int MOD = 2017;
const int MAXN = 35;

int sz;  /* matrix dimension: n cities + 1 dead state */

struct Mat {
    int a[MAXN][MAXN];
    Mat() { memset(a, 0, sizeof(a)); }
};

static Mat mul(const Mat &x, const Mat &y) {
    Mat z;
    for (int i = 0; i < sz; i++) {
        for (int k = 0; k < sz; k++) {
            if (x.a[i][k] == 0) continue;
            int xik = x.a[i][k];
            for (int j = 0; j < sz; j++) {
                z.a[i][j] = (int)((z.a[i][j] + (long long)xik * y.a[k][j]) % MOD);
            }
        }
    }
    return z;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    sz = n + 1;  /* 0..n-1 are cities, n is the exploded state */
    Mat base;

    /* stay in place */
    for (int i = 0; i < n; i++) base.a[i][i] = 1;

    /* roads: one step moves to an adjacent city */
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        --u; --v;
        base.a[u][v] = 1;
        base.a[v][u] = 1;
    }

    /* self-destruct from any city, and the dead state absorbs everything */
    for (int i = 0; i < n; i++) base.a[i][n] = 1;
    base.a[n][n] = 1;

    int t;
    scanf("%d", &t);

    /* identity matrix */
    Mat res;
    for (int i = 0; i < sz; i++) res.a[i][i] = 1;

    /* base^t by binary exponentiation */
    Mat p = base;
    while (t > 0) {
        if (t & 1) res = mul(res, p);
        p = mul(p, p);
        t >>= 1;
    }

    int ans = 0;
    for (int j = 0; j < sz; j++) ans = (ans + res.a[0][j]) % MOD;
    printf("%d\n", ans);
    return 0;
}
