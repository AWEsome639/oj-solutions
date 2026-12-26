#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 998244353;

// DP[i][bal]: number of ways to fill first i chars, with balance 'bal'
int main() {
    string S;
    cin >> S;
    int n = S.size();

    // dp[cur][bal] = number of ways
    // We only need two rows: previous and current
    vector<int> dp_prev(n+2, 0), dp_cur(n+2, 0);
    dp_prev[0] = 1; // Empty prefix, balance 0

    for (int i = 0; i < n; ++i) {
        fill(dp_cur.begin(), dp_cur.end(), 0);
        for (int bal = 0; bal <= n; ++bal) {
            if (dp_prev[bal] == 0) continue;
            // Try to put '('
            if (S[i] == '(' || S[i] == '?') {
                dp_cur[bal+1] = (dp_cur[bal+1] + dp_prev[bal]) % MOD;
            }
            // Try to put ')'
            if ((S[i] == ')' || S[i] == '?') && bal > 0) {
                dp_cur[bal-1] = (dp_cur[bal-1] + dp_prev[bal]) % MOD;
            }
        }
        swap(dp_prev, dp_cur);
    }
    // Only balanced strings (balance 0) are valid
    cout << dp_prev[0] << endl;
    return 0;
}
