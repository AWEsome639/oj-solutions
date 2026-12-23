#include <bits/stdc++.h>
using namespace std;

int main() {
    // 读入 n
    int n;
    cin >> n;

    // 读入数组 a
    vector<int> a(n + 1, 0); // 使用前缀和，a[0] 保留为 0
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    // 构建前缀和数组
    vector<int> prefixSum(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        prefixSum[i] = prefixSum[i - 1] + a[i];
    }

    // 读入 m
    int m;
    cin >> m;

    // 处理每个区间查询
    while (m--) {
        int l, r;
        cin >> l >> r;
        // 输出区间和
        cout << prefixSum[r] - prefixSum[l - 1] << '\n';
    }

    return 0;
}
