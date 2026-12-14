#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long M;
    cin >> N >> M;

    vector<int> K(N), C(N);
    for (int i = 0; i < N; ++i) cin >> K[i];
    for (int i = 0; i < N; ++i) cin >> C[i];

    int maxCost = 0;
    for (int i = 0; i < N; ++i) maxCost += K[i] * C[i];

    // dp[c] = max display strategies achievable with total cost c (capped at M)
    vector<long long> dp(maxCost + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        vector<long long> ndp = dp; // skip this hero: factor 1
        for (int c = 0; c <= maxCost; ++c) {
            if (dp[c] == 0) continue;
            for (int k = 1; k <= K[i]; ++k) {
                int nc = c + k * C[i];
                if (nc > maxCost) break;
                long long val = dp[c] * k;
                if (val > M) val = M;
                ndp[nc] = max(ndp[nc], val);
            }
        }
        dp.swap(ndp);
    }

    for (int c = 0; c <= maxCost; ++c) {
        if (dp[c] >= M) {
            cout << c << "\n";
            return 0;
        }
    }
    cout << -1 << "\n";
    return 0;
}
