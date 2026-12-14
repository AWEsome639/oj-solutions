#include <bits/stdc++.h>
using namespace std;

// number of decimal digits of x
static int numLen(int x) {
    int c = 0;
    while (x > 0) { ++c; x /= 10; }
    return c;
}

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();

    // dp[i][j] = shortest folded length of s[i..j]
    vector<vector<int> > dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) dp[i][i] = 1;

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j = i + len - 1;
            int best = len;                     // keep the characters as they are

            // split into two independent parts
            for (int m = i; m < j; ++m) {
                best = min(best, dp[i][m] + dp[m + 1][j]);
            }

            // fold the whole segment: cnt copies of a block of length p
            for (int p = 1; p * 2 <= len; ++p) {
                if (len % p != 0) continue;
                bool periodic = true;
                for (int t = i + p; t <= j; ++t) {
                    if (s[t] != s[t - p]) { periodic = false; break; }
                }
                if (!periodic) continue;
                int cnt = len / p;
                best = min(best, dp[i][i + p - 1] + 2 + numLen(cnt));
            }

            dp[i][j] = best;
        }
    }

    cout << dp[0][n - 1] << "\n";
    return 0;
}
