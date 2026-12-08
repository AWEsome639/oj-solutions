// P1287 盒子与球：n 个不同球放入 r 个不同盒子，不允许空盒
// 答案 = r! * S(n,r)，其中 S 为第二类斯特林数
// S[i][j] = S[i-1][j-1] + j * S[i-1][j]
#include <cstdio>
typedef long long ll;
int main() {
    int n, r;
    if (scanf("%d %d", &n, &r) != 2) return 0;
    static ll S[15][15];
    S[0][0] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= i; ++j)
            S[i][j] = S[i-1][j-1] + (ll)j * S[i-1][j];
    ll fact = 1;
    for (int i = 2; i <= r; ++i) fact *= i;
    printf("%lld\n", S[n][r] * fact);
    return 0;
}
