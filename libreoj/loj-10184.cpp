// LOJ 10184 「一本通 5.6 例 1」任务安排 1
// N <= 5000, O(N^2) DP:
//   dp[i] = min_{j<i} dp[j] + (S + sumT[i]-sumT[j]) * (sumC[n]-sumC[j])
// 每批 (S+T_b) 只对其后所有任务(含自身)的 C 后缀产生贡献.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long S;
    if (!(cin >> n)) return 0;
    cin >> S;
    vector<long long> preT(n + 1, 0), preC(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long t, c;
        cin >> t >> c;
        preT[i] = preT[i - 1] + t;
        preC[i] = preC[i - 1] + c;
    }
    const long long INF = LLONG_MAX / 4;
    vector<long long> dp(n + 1, INF);
    dp[0] = 0;
    for (int i = 1; i <= n; ++i) {
        long long restC = preC[n];
        for (int j = 0; j < i; ++j) {
            long long v = dp[j] + (S + preT[i] - preT[j]) * (restC - preC[j]);
            if (v < dp[i]) dp[i] = v;
        }
    }
    cout << dp[n] << "\n";
    return 0;
}
