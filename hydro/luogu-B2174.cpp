#include <bits/stdc++.h>
using namespace std;

int main() {
    // 读入 n 和 V
    int n, V;
    cin >> n >> V;

    // 定义物品的体积和价值数组
    vector<int> w(n), val(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i] >> val[i];
    }

    // 定义 dp 数组，dp[j] 表示容量为 j 时的最大价值
    vector<int> dp(V + 1, 0);

    // 完全背包问题的动态规划
    for (int i = 0; i < n; ++i) {
        for (int j = w[i]; j <= V; ++j) {
            dp[j] = max(dp[j], dp[j - w[i]] + val[i]);
        }
    }

    // 输出结果
    cout << dp[V] << endl;

    return 0;
}
