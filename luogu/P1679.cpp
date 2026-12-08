// P1679 神奇的四次方数：把 m 拆成最少数量的四次方之和（完全背包）
// m ≤ 1e5 ⇒ 四次方只有 1^4..17^4 共 17 个
#include <cstdio>
#include <algorithm>
using namespace std;
static int dp[100005];
int main() {
    int m;
    if (scanf("%d", &m) != 1) return 0;
    const int INF = 1000000;
    for (int i = 1; i <= m; ++i) dp[i] = INF;
    dp[0] = 0;
    for (int b = 1; ; ++b) {
        int p = b * b * b * b;
        if (p > m) break;
        for (int i = p; i <= m; ++i)
            if (dp[i - p] + 1 < dp[i]) dp[i] = dp[i - p] + 1;
    }
    printf("%d\n", dp[m]);
    return 0;
}
