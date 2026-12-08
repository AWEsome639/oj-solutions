// P1644 跳马问题：从 (0,0) 跳到 (m,n)，只准往右跳（dx>0），数路径条数
// 马走日：(±1,±2) (±2,±1)；保留 dx>0 的四个方向 ⇒ DAG，按 x 递增 DP
#include <cstdio>
static long long dp[25][25];
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    dp[0][0] = 1;
    const int dx[4] = {1, 1, 2, 2}, dy[4] = {2, -2, 1, -1};
    for (int x = 0; x <= m; ++x)
        for (int y = 0; y <= n; ++y) {
            if (!dp[x][y]) continue;
            for (int k = 0; k < 4; ++k) {
                int nx = x + dx[k], ny = y + dy[k];
                if (nx < 0 || nx > m || ny < 0 || ny > n) continue;
                dp[nx][ny] += dp[x][y];
            }
        }
    printf("%lld\n", dp[m][n]);
    return 0;
}
