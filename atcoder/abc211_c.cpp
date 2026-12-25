#include <bits/stdc++.h>
using namespace std;

// Modulo constant
const int MOD = 1000000007;

// The target sequence
const string target = "chokudai";

int main() {
    // Read input string
    string S;
    cin >> S;
    int N = S.size();

    // dp[i]: number of ways to form first i characters of target
    // dp[0] = 1: empty prefix can always be formed
    vector<int> dp(9, 0);
    dp[0] = 1;

    // For each character in S
    for (int i = 0; i < N; ++i) {
        // For each position in target, from back to front
        for (int j = 7; j >= 0; --j) {
            if (S[i] == target[j]) {
                dp[j+1] = (dp[j+1] + dp[j]) % MOD;
            }
        }
    }

    // Output the number of ways to form the whole target
    cout << dp[8] << endl;
    return 0;
}
