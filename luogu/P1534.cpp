// P1534 不高兴的津津（升级版）
// 第 i 天的不高兴程度 = (前 i 天的累计学习时间) − 8*i；答案为 n 天求和
#include <cstdio>
typedef long long ll;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ll cum = 0, ans = 0;
    for (int i = 1; i <= n; ++i) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        cum += a + b;
        ans += cum - 8LL * i;
    }
    printf("%lld\n", ans);
    return 0;
}
