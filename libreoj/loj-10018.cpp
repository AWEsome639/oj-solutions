// LOJ 10018 「一本通 1.3 例 1」数的划分
// 将 n 无序拆成恰好 k 个正整数之和的方案数: p(n,k) = p(n-1,k-1) + p(n-k,k)
// n<=200, k<=6; O(nk)
#include <cstdio>

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    static long long f[205][8];
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= k; ++j) {
            f[i][j] = f[i - 1][j - 1];
            if (i >= j) f[i][j] += f[i - j][j];
        }
    printf("%lld\n", f[n][k]);
    return 0;
}
