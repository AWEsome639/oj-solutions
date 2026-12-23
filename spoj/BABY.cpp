#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> baby(n), target(n);
        for (int i = 0; i < n; ++i) cin >> baby[i];
        for (int i = 0; i < n; ++i) cin >> target[i];

        int total = 1 << n;

        // popcount for every mask
        vector<int> pc(total, 0);
        for (int mask = 1; mask < total; ++mask) {
            pc[mask] = pc[mask >> 1] + (mask & 1);
        }

        const int INF = 1000000000;
        vector<int> dp(total, INF);
        dp[0] = 0;

        for (int mask = 0; mask < total; ++mask) {
            int i = pc[mask];
            if (i >= n || dp[mask] == INF) continue;

            for (int j = 0; j < n; ++j) {
                if (mask & (1 << j)) continue;

                int nextMask = mask | (1 << j);
                int cost = dp[mask] + abs(i - j) + abs(baby[i] - target[j]);
                if (cost < dp[nextMask]) {
                    dp[nextMask] = cost;
                }
            }
        }

        cout << dp[total - 1] << '\n';
    }

    return 0;
}
