// P5743 【深基7.习8】猴子吃桃
// 第 n 天早上只剩 1 个；每天吃掉"剩余的一半再加一个"
// 逆推：p_{d-1} = (p_d + 1) * 2，从第 n 天倒推回第 1 天早上
#include <cstdio>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int peaches = 1;                 // 第 n 天早上剩下 1 个
    for (int day = n; day >= 2; --day) {
        peaches = (peaches + 1) * 2; // 逆推前一天的数量
    }
    printf("%d\n", peaches);
    return 0;
}
