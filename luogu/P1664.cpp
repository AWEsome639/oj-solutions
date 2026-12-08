// P1664 每日打卡心情好：连续天数 + 漏签衰减（漏 n 天减 2^(n-1)，且不降到 0 以下）
// 奖励档：1-2 天→1，3-6→2，7-29→3，30-119→4，120-364→5，>=365→6
#include <cstdio>
static int pts(long long s) {
    if (s >= 365) return 6;
    if (s >= 120) return 5;
    if (s >= 30)  return 4;
    if (s >= 7)   return 3;
    if (s >= 3)   return 2;
    return 1;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    long long streak = 0, total = 0;
    int miss = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (x == 1) {
            if (miss > 0) {
                streak -= (miss >= 40) ? (1LL << 40) : (1LL << (miss - 1));
                if (streak < 0) streak = 0;
                miss = 0;
            }
            ++streak;
            total += pts(streak);
        } else ++miss;
    }
    printf("%lld\n", total);
    return 0;
}
