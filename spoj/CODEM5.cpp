#include <bits/stdc++.h>
using namespace std;

// INF is a large enough value for impossible cases
const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> w(n);
        for (int i = 0; i < n; ++i) cin >> w[i];

        vector<int> dp(k + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < n; ++i) {
            int wi = w[i];
            // Traverse backwards to ensure each object is used at most once
            for (int s = k; s >= wi; --s) {
                if (dp[s - wi] < INF) {
                    dp[s] = min(dp[s], dp[s - wi] + 1);
                }
            }
        }
        if (dp[k] < INF) {
            cout << dp[k] << '\n';
        } else {
            cout << "impossible\n";
        }
    }
    return 0;
}
