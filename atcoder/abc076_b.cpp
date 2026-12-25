#include <bits/stdc++.h>
using namespace std;

// Solve the problem using DP
int main() {
    // Read input
    int N, K;
    cin >> N >> K;

    // dp[i][j]: minimum value after i operations, with j times of operation A (double)
    // Since N <= 10, we can try all possible numbers of A operations (from 0 to N)
    int ans = INT_MAX;
    for (int a = 0; a <= N; ++a) {
        int b = N - a; // number of B operations (add K)
        int val = 1;
        // Apply a times operation A (double)
        for (int i = 0; i < a; ++i) val *= 2;
        // Apply b times operation B (add K)
        val += b * K;
        ans = min(ans, val);
    }
    cout << ans << endl;
    return 0;
}
