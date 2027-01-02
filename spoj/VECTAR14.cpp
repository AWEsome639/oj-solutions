#include <cstdio>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

static const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;
        int n = (int)s.size();

        // dp[b]: number of distinct valid-prefix subsequences with balance b
        vector<int> dp(n + 2, 0);
        vector<int> prevOpen(n + 2, 0);
        vector<int> prevClose(n + 2, 0);
        dp[0] = 1;  // empty subsequence

        for (char ch : s) {
            vector<int> old = dp;  // state before processing this character
            if (ch == '(') {
                for (int b = n; b >= 0; --b) {
                    if (old[b]) {
                        int add = (old[b] - prevOpen[b] + MOD) % MOD;
                        dp[b + 1] = (dp[b + 1] + add) % MOD;
                    }
                }
                prevOpen = old;
            } else {
                for (int b = 1; b <= n; ++b) {
                    if (old[b]) {
                        int add = (old[b] - prevClose[b] + MOD) % MOD;
                        dp[b - 1] = (dp[b - 1] + add) % MOD;
                    }
                }
                prevClose = old;
            }
        }

        cout << dp[0] << '\n';
    }
    return 0;
}
