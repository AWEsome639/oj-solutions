// P1599 结算日（USACO09MAR Payback）
// Bessie 从 0 出发，必须走到 N（最后一头牛处）结束。
// 基础距离 = N。沿途累加欠款：一旦余额 < 0，记下「第一个付不起的位置」；
// 等余额回升到 >= 0（此时能付清这段），就要折返这一段 ⇒ 额外 2×(i − unpaidFrom)
#include <cstdio>
static int d[100005];
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &d[i]);
    long long ans = n, money = 0;
    int unpaidFrom = -1;
    for (int i = 1; i <= n; ++i) {
        money += d[i];
        if (money < 0 && unpaidFrom == -1) unpaidFrom = i;
        if (money >= 0 && unpaidFrom != -1) { ans += 2LL * (i - unpaidFrom); unpaidFrom = -1; }
    }
    printf("%lld\n", ans);
    return 0;
}
