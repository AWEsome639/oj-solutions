#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int Q, M, K;
        cin >> Q >> M >> K;
        vector<int> N(M), R(K);
        for (int i = 0; i < M; ++i) cin >> N[i];
        for (int i = 0; i < K; ++i) cin >> R[i];
        int sumF = 0;
        for (int x : N) sumF += x;
        // subset sum for fields
        vector<bool> dp(Q + 1, false);
        dp[0] = true;
        for (int x : N) {
            for (int j = Q; j >= x; --j) {
                if (dp[j - x]) dp[j] = true;
            }
        }
        if (dp[Q]) {
            cout << Q << "\n";
            continue;
        }
        if (sumF >= Q) {
            // not representable but enough total
            cout << Q - 1 << "\n";
            continue;
        }
        // all fields full
        int rem = Q - sumF;
        // greedy strips
        sort(R.begin(), R.end(), greater<int>());
        int cnt = 0;
        int acc = 0;
        for (int x : R) {
            if (acc >= rem) break;
            acc += x;
            cnt++;
        }
        // if not enough strips? but problem says possible? assume yes
        cout << Q - cnt << "\n";
    }
    return 0;
}
