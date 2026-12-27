#include <bits/stdc++.h>
using namespace std;

// PIGBANK - Piggy Bank
// Unbounded Knapsack: minimize total value to reach exact weight

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int E, F;
        cin >> E >> F;
        int W = F - E;
        int N;
        cin >> N;
        vector<int> P(N), wt(N);
        for (int i = 0; i < N; ++i) {
            cin >> P[i] >> wt[i];
        }
        const int INF = 1e9+7;
        vector<int> dp(W + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < N; ++i) {
            for (int w = wt[i]; w <= W; ++w) {
                if (dp[w - wt[i]] != INF) {
                    dp[w] = min(dp[w], dp[w - wt[i]] + P[i]);
                }
            }
        }
        if (dp[W] == INF) {
            cout << "This is impossible.\n";
        } else {
            cout << "The minimum amount of money in the piggy-bank is " << dp[W] << ".\n";
        }
    }
    return 0;
}
