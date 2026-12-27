#include <bits/stdc++.h>
using namespace std;

// Function to compute LCS length using DP
int lcs(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    // dp[i][j]: LCS length of a[0..i-1], b[0..j-1]
    int dp[8][8] = {};
    for (int i = 0; i <= n; ++i) dp[i][0] = 0;
    for (int j = 0; j <= m; ++j) dp[0][j] = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i-1] == b[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
    return dp[n][m];
}

int main() {
    string a, b;
    cin >> a >> b;
    cout << lcs(a, b) << endl;
    return 0;
}
