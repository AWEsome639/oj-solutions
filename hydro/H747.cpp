#include <cstdio>
#include <cstring>

// bzoj-P1197 [HNOI2006] The Fairy's Magic
// n-dimensional space divided by m hyperspheres; maximum regions.
// f[k][0] = 1, f[1][i] = 2*i, f[k][i] = f[k][i-1] + f[k-1][i-1].
// Input: m (spells), n (dimension). Output: f[n][m].
int main() {
    int m, n;
    scanf("%d%d", &m, &n);

    long long f[16][101];
    memset(f, 0, sizeof(f));

    for (int i = 0; i <= n; ++i) f[i][0] = 1;
    for (int j = 1; j <= m; ++j) f[1][j] = 2LL * j;

    for (int k = 2; k <= n; ++k)
        for (int j = 1; j <= m; ++j)
            f[k][j] = f[k][j - 1] + f[k - 1][j - 1];

    printf("%lld\n", f[n][m]);
    return 0;
}
