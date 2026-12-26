#include <bits/stdc++.h>
using namespace std;

// This function computes the minimal number of keystrokes
// to type S using the described cash register rules.
int main() {
    string S;
    cin >> S;
    int n = S.size();
    int ans = n; // worst case: all single digits

    // dp[i]: minimal keystrokes to type S[0..i-1]
    vector<int> dp(n + 1, INT_MAX);
    dp[0] = 0;

    for (int i = 0; i < n; ++i) {
        // Option 1: type S[i] as a single digit key (not '00')
        dp[i + 1] = min(dp[i + 1], dp[i] + 1);

        // Option 2: if S[i] and S[i+1] are both '0', can type '00'
        if (i + 2 <= n && S[i] == '0' && S[i + 1] == '0') {
            dp[i + 2] = min(dp[i + 2], dp[i] + 1);
        }
    }
    cout << dp[n] << endl;
    return 0;
}
