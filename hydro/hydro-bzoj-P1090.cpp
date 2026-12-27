#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = (int)s.size();
    const int INF = 1e9;
    vector<vector<int>> dp(n, vector<int>(n, INF));
    
    for (int i = 0; i < n; ++i) dp[i][i] = 1;
    
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = len; // no fold
            // split
            for (int k = l; k < r; ++k) {
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k+1][r]);
            }
            // check repetition
            for (int p = 1; p <= len; ++p) {
                if (len % p != 0) continue;
                bool ok = true;
                for (int i = l + p; i <= r; ++i) {
                    if (s[i] != s[i - p]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    int rep = len / p;
                    int digits = 0;
                    int tmp = rep;
                    while (tmp > 0) {
                        digits++;
                        tmp /= 10;
                    }
                    int cand = digits + 2 + dp[l][l + p - 1];
                    dp[l][r] = min(dp[l][r], cand);
                }
            }
        }
    }
    
    cout << dp[0][n-1] << "\n";
    return 0;
}
