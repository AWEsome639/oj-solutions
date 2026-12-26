#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 998244353;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    // dp[i][d]: number of i-digit numbers ending with digit d (1 <= d <= 9)
    // We only need two rows: previous and current
    vector<int> prev(10, 0), curr(10, 0);

    // Base case: 1-digit numbers
    for (int d = 1; d <= 9; ++d) prev[d] = 1;

    for (int len = 2; len <= N; ++len) {
        for (int d = 1; d <= 9; ++d) {
            curr[d] = prev[d];
            if (d > 1) curr[d] = (curr[d] + prev[d-1]) % MOD;
            if (d < 9) curr[d] = (curr[d] + prev[d+1]) % MOD;
        }
        prev.swap(curr);
    }

    int ans = 0;
    for (int d = 1; d <= 9; ++d) {
        ans = (ans + prev[d]) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
