#include <bits/stdc++.h>
// 2395: Railway Trip (JOISC 2017) - min intermediate stops per query, doubling
using namespace std;

static const int MAXN = 100005;
static const int LOG = 20;

int n, K, Q;
int a[MAXN];
int stk[MAXN];
int l[MAXN][LOG], r[MAXN][LOG];

int main() {
    scanf("%d %d %d", &n, &K, &Q);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    int Jmax = 31 - __builtin_clz(n);
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < LOG; ++j) { l[i][j] = 1; r[i][j] = n; }
    }

    int z = 0;
    for (int i = 1; i <= n; ++i) {
        while (z && a[i] > a[stk[z]]) --z;
        l[i][0] = z ? stk[z] : 1;
        stk[++z] = i;
    }
    z = 0;
    for (int i = n; i >= 1; --i) {
        while (z && a[i] > a[stk[z]]) --z;
        r[i][0] = z ? stk[z] : n;
        stk[++z] = i;
    }

    for (int j = 1; j <= Jmax; ++j) {
        for (int i = 1; i <= n; ++i) {
            l[i][j] = min(l[l[i][j - 1]][j - 1], l[r[i][j - 1]][j - 1]);
            r[i][j] = max(r[r[i][j - 1]][j - 1], r[l[i][j - 1]][j - 1]);
        }
    }

    while (Q--) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == v) { printf("0\n"); continue; }
        if (u > v) swap(u, v);
        int q = 0;
        int x = u, y = u;
        for (int j = Jmax, f, g; j >= 0; --j) {
            f = min(l[x][j], l[y][j]);
            g = max(r[x][j], r[y][j]);
            if (g < v) { x = f; y = g; q |= 1 << j; }
        }
        u = y;
        x = y = v;
        for (int j = Jmax, f, g; j >= 0; --j) {
            f = min(l[x][j], l[y][j]);
            g = max(r[x][j], r[y][j]);
            if (f > u) { x = f; y = g; q += 1 << j; }
        }
        printf("%d\n", q);
    }
    return 0;
}
