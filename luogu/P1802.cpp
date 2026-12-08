// P1802 5倍经验日：dp[j] = 用「至多 j 个药」能拿的最大经验
// 每个好友：不赢 ⇒ +lose（不耗药）；赢 ⇒ 需 j≥use，+win
#include <cstdio>
#include <algorithm>
using namespace std;
static long long dp[1005];
int main() {
    int n, x;
    if (scanf("%d %d", &n, &x) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        long long lose, win; int use;
        scanf("%lld %lld %d", &lose, &win, &use);
        for (int j = x; j >= 0; --j) {
            long long v = dp[j] + lose;
            if (j >= use) v = max(v, dp[j - use] + win);
            dp[j] = v;
        }
    }
    printf("%lld\n", dp[x] * 5);
    return 0;
}
