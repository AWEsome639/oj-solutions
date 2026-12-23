#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;
    n = (int)s.size();
    if (n <= 1) { cout << 0 << '\n'; return 0; }

    // dp[j] after finishing row i = min insertions for substring s[i..j]
    vector<int> dp(n, 0);
    for (int i = n - 1; i >= 0; --i) {
        dp[i] = 0;
        int diag = 0; // previous row's dp[i+1][j-1]
        for (int j = i + 1; j < n; ++j) {
            int old = dp[j]; // dp[i+1][j]
            if (s[i] == s[j]) {
                dp[j] = diag;
            } else {
                dp[j] = 1 + min(dp[j], dp[j - 1]);
            }
            diag = old;
        }
    }
    cout << dp[n - 1] << '\n';
    return 0;
}
