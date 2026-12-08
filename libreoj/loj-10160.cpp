// LOJ 10160 「一本通 5.2 练习 3」周年纪念晚会
// 树形 DP (最大权独立集, 支持负权):
//   dp[u][0] = sum max(dp[v][0], dp[v][1])   // u 不参加
//   dp[u][1] = p[u] + sum dp[v][0]           // u 参加
// 森林 -> 虚根 0 (p=0) 汇总, 答案 = sum max(dp[root][0], dp[root][1]) >= 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> p(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    vector<vector<int>> ch(n + 1);
    vector<int> par(n + 1, 0);
    int a, b;
    while (cin >> a >> b) {
        if (a == 0 && b == 0) break;
        par[a] = b;
        ch[b].push_back(a);
    }
    // 迭代后序
    vector<int> order;
    order.reserve(n);
    for (int r = 1; r <= n; ++r) {
        if (par[r] == 0) {
            vector<int> st{r};
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                order.push_back(u);
                for (int v : ch[u]) st.push_back(v);
            }
        }
    }
    vector<array<long long, 2>> dp(n + 1);
    for (int i = 0; i <= n; ++i) dp[i] = {0, 0};
    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx];
        long long take = p[u], skip = 0;
        for (int v : ch[u]) {
            take += dp[v][0];
            skip += max(dp[v][0], dp[v][1]);
        }
        dp[u][0] = skip;
        dp[u][1] = take;
    }
    long long ans = 0;
    for (int r = 1; r <= n; ++r)
        if (par[r] == 0) ans += max(dp[r][0], dp[r][1]);
    cout << ans << "\n";
    return 0;
}
