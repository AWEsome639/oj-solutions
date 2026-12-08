// P1734 最大约数和：选若干个【不同】正整数使和 ≤ S，最大化它们的真因子和之和
// = 0/1 背包：物品 i 重量 i、价值 ds(i)
#include <cstdio>
#include <algorithm>
using namespace std;
static int dp[1005];
static int ds(int n) {
    if (n <= 1) return 0;
    int s = 1;
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) { s += d; if (d * d != n) s += n / d; }
    return s;
}
int main() {
    int S;
    if (scanf("%d", &S) != 1) return 0;
    for (int i = 1; i <= S; ++i) {
        int w = i, v = ds(i);
        for (int j = S; j >= w; --j) dp[j] = max(dp[j], dp[j - w] + v);
    }
    printf("%d\n", dp[S]);
    return 0;
}
