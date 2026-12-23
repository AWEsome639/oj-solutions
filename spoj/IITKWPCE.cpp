#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();
        vector<unsigned char> pal((size_t)n * n, 0);
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i; j < n; ++j) {
                if (s[i] == s[j] && (j - i < 2 || pal[(size_t)(i + 1) * n + (j - 1)])) {
                    pal[(size_t)i * n + j] = 1;
                }
            }
        }
        vector<int> dp(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            dp[i + 1] = i + 1;
            for (int j = 0; j <= i; ++j) {
                if (pal[(size_t)j * n + i] && dp[j] + 1 < dp[i + 1]) {
                    dp[i + 1] = dp[j] + 1;
                }
            }
        }
        cout << dp[n] << '\n';
    }
    return 0;
}
