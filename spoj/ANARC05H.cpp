#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int caseNo = 1;
    while (cin >> s) {
        if (s == "bye") break;
        int n = (int)s.size();
        int maxSum = 9 * n;
        vector<vector<long long>> dp(n + 1, vector<long long>(maxSum + 1, 0));
        dp[0][0] = 1;
        for (int pos = 0; pos < n; ++pos) {
            for (int last = 0; last <= maxSum; ++last) {
                long long ways = dp[pos][last];
                if (ways == 0) continue;
                int sum = 0;
                for (int end = pos; end < n; ++end) {
                    sum += s[end] - '0';
                    if (sum >= last) dp[end + 1][sum] += ways;
                }
            }
        }
        long long ans = 0;
        for (int last = 0; last <= maxSum; ++last) ans += dp[n][last];
        cout << caseNo << ". " << ans << "\n";
        ++caseNo;
    }
    return 0;
}
