#include <bits/stdc++.h>
using namespace std;

// DP solution for HPPROF - Help Professor
int main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1; // empty prefix

    for (int i = 0; i < n; ++i) {
        if (dp[i] == 0) continue;
        // Single digit, always valid (0..9)
        dp[i + 1] += dp[i];
        // Two digits, s[i] != '0', value <= 20
        if (i + 1 < n && s[i] != '0') {
            int val = (s[i] - '0') * 10 + (s[i + 1] - '0');
            if (val <= 20) {
                dp[i + 2] += dp[i];
            }
        }
    }
    cout << dp[n] << endl;
    return 0;
}
