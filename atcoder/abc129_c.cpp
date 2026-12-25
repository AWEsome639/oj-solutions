#include <bits/stdc++.h>
using namespace std;

// Modulo constant
const int MOD = 1000000007;

int main() {
    // Input N (number of steps), M (number of broken steps)
    int N, M;
    cin >> N >> M;

    // broken[i] == true if step i is broken
    vector<bool> broken(N + 1, false);
    for (int i = 0; i < M; ++i) {
        int a;
        cin >> a;
        broken[a] = true;
    }

    // dp[i]: number of ways to reach step i
    vector<int> dp(N + 1, 0);
    dp[0] = 1; // Start at step 0

    for (int i = 1; i <= N; ++i) {
        if (broken[i]) {
            dp[i] = 0; // Can't stand on broken step
        } else {
            // From i-1
            dp[i] = dp[i - 1];
            // From i-2
            if (i >= 2) {
                dp[i] = (dp[i] + dp[i - 2]) % MOD;
            }
        }
    }

    cout << dp[N] << endl;
    return 0;
}
