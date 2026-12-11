#include <cstdio>
#include <cstring>

static int f[151][151][21][21];

int main() {
    int boys, girls, k;
    if (scanf("%d %d %d", &boys, &girls, &k) != 3) return 0;
    memset(f, 0, sizeof(f));
    f[0][0][0][0] = 1;
    for (int i = 0; i <= boys; ++i)
        for (int j = 0; j <= girls; ++j)
            for (int lo = 0; lo <= k; ++lo)
                for (int hi = 0; lo + hi <= k; ++hi) {
                    int ways = f[i][j][lo][hi];
                    if (!ways) continue;
                    if (i < boys) {
                        int nlo = lo + 1, nhi = hi > 0 ? hi - 1 : 0;
                        if (nlo + nhi <= k) {
                            f[i + 1][j][nlo][nhi] += ways;
                            if (f[i + 1][j][nlo][nhi] >= 12345678) f[i + 1][j][nlo][nhi] -= 12345678;
                        }
                    }
                    if (j < girls) {
                        int nlo = lo > 0 ? lo - 1 : 0, nhi = hi + 1;
                        if (nlo + nhi <= k) {
                            f[i][j + 1][nlo][nhi] += ways;
                            if (f[i][j + 1][nlo][nhi] >= 12345678) f[i][j + 1][nlo][nhi] -= 12345678;
                        }
                    }
                }
    int ans = 0;
    for (int lo = 0; lo <= k; ++lo)
        for (int hi = 0; lo + hi <= k; ++hi) {
            ans += f[boys][girls][lo][hi];
            if (ans >= 12345678) ans -= 12345678;
        }
    printf("%d\n", ans);
    return 0;
}
