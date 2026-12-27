#include <bits/stdc++.h>
// Paint problem, DP solution
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    // dp[l][r]: min steps to paint s[l..r]
    int dp[55][55] = {0};
    for (int len = 1; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = INT_MAX;
            // Paint s[l..r] in one go if all same
            if (len == 1) {
                dp[l][r] = 1;
            } else {
                for (int k = l; k < r; ++k) {
                    int tmp = dp[l][k] + dp[k+1][r];
                    // If s[k] == s[r], can merge last paint
                    if (s[k] == s[r]) tmp--;
                    dp[l][r] = min(dp[l][r], tmp);
                }
            }
        }
    }
    cout << dp[0][n-1] << endl;
    return 0;
}
