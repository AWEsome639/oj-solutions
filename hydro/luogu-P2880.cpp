#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 50005;
static const int LOGN = 17; /* 2^16 = 65536 > 5*10^4, so 17 levels are enough */

int n, q;
int a[MAXN];
int mn[LOGN][MAXN], mx[LOGN][MAXN]; /* sparse table for range min / range max */
int lg2v[MAXN];                     /* lg2v[x] = floor(log2(x)) */

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    /* precompute floor(log2) for lengths 1..n */
    lg2v[1] = 0;
    for (int i = 2; i <= n; i++) lg2v[i] = lg2v[i / 2] + 1;

    for (int i = 1; i <= n; i++) {
        mn[0][i] = a[i];
        mx[0][i] = a[i];
    }

    /* level k covers blocks of length 2^k, built from two blocks of 2^(k-1) */
    for (int k = 1; (1 << k) <= n; k++) {
        int half = 1 << (k - 1);
        int len = 1 << k;
        for (int i = 1; i + len - 1 <= n; i++) {
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][i + half]);
            mx[k][i] = max(mx[k - 1][i], mx[k - 1][i + half]);
        }
    }

    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (l > r) { int t = l; l = r; r = t; }

        int k = lg2v[r - l + 1];
        int hi = max(mx[k][l], mx[k][r - (1 << k) + 1]);
        int lo = min(mn[k][l], mn[k][r - (1 << k) + 1]);
        printf("%d\n", hi - lo);
    }
    return 0;
}
