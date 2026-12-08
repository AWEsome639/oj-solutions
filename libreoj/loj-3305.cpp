// LOJ-3305 「联合省选 2020 B」卡牌游戏
// 每次把最左边的 L>=2 张合成 1 张放到最左，得分 += 被合并的卡牌分值之和。
// 任何一次操作的被合并卡牌始终是原序列的前缀 1..p（p 严格递增），
// 所以每次操作的得分 = 原序列前缀和 S(p)。链上可任意挑 p（2<=p<=n），
// 故答案 = sum_{p=2..n} max(S(p), 0)。
#include <cstdio>
#include <algorithm>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long pref = 0, ans = 0;
    for (int i = 1; i <= n; i++) {
        long long a;
        scanf("%lld", &a);
        pref += a;
        if (i >= 2 && pref > 0) ans += pref;  // 只取正贡献的前缀
    }
    printf("%lld\n", ans);
    return 0;
}
