// P1855 榨取kkksc03：二维 0/1 背包，物品价值恒为 1（最多帮几个人）
#include <cstdio>
#include <algorithm>
using namespace std;
static int dp[1005][1005];
int main() {
    int n, T, M;
    if (scanf("%d %d %d", &n, &T, &M) != 3) return 0;
    for (int k = 0; k < n; ++k) {
        int t, m;
        scanf("%d %d", &t, &m);
        for (int i = T; i >= t; --i)
            for (int j = M; j >= m; --j)
                dp[i][j] = max(dp[i][j], dp[i - t][j - m] + 1);
    }
    printf("%d\n", dp[T][M]);
    return 0;
}
