// LOJ 6217 扑克牌
//
// 观察：把牌堆看成环。操作 2（把顶牌放到底）不消耗牌、也不限次数，所以"当前顶牌"
// 可以是环上任意一张牌 —— 旋转是免费的。操作 1 等价于：从当前顶牌开始，沿环顺时针
// 连续删掉 a 张牌（含顶牌自己），获得 b。
//
// 于是：选择一组合法的"打出"的牌集合 F。每次打出 i 会消耗 a_i 张牌（自己的 1 张
// 加上 a_i-1 张陪葬牌），被消耗的牌互不重复，总消耗 sum_{i in F} a_i <= n。
// 反过来，只要 sum a_i <= n，就总能安排顺次（剩余的牌足够做陪葬），
// 因此答案是容量为 n 的 0/1 背包：重量 a_i，价值 b_i。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &a[i], &b[i]);

    vector<long long> dp(n + 1, 0);   // dp[j] = 容量 j 内能拿到的最大愉悦度
    for (int i = 0; i < n; i++) {
        if (a[i] > n) continue;       // 题面保证 a_i <= n
        for (int j = n; j >= a[i]; j--)
            dp[j] = max(dp[j], dp[j - a[i]] + b[i]);
    }
    printf("%lld\n", dp[n]);
    return 0;
}
