#include <bits/stdc++.h>
using namespace std;

// Allowed scoring plays
const vector<int> plays = {2, 3, 6, 7, 8};

int main() {
    int S;
    cin >> S;

    // Compute answer modulo 10000 for all S
    const long long MOD = 10000;
    vector<long long> dp(S + 1, 0);
    dp[0] = 1; // Base case: one way to score 0 (empty sequence)

    for (int i = 1; i <= S; ++i) {
        for (int p : plays) {
            if (i >= p) {
                dp[i] = (dp[i] + dp[i - p]) % MOD;
            }
        }
    }

    cout << dp[S] << endl;
    return 0;
}
