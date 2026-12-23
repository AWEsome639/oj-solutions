#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<int> X(N), Y(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i] >> Y[i];
    }

    const long long INF = (1LL << 60);
    int half = N / 2;

    vector<long long> dp(half + 2, INF);
    dp[0] = 0;

    // Process pilots from oldest to youngest.
    for (int i = N - 1; i >= 0; --i) {
        vector<long long> ndp(half + 2, INF);

        for (int j = 0; j <= half; ++j) {
            if (dp[j] == INF) continue;

            // Use pilot i as a captain; he waits for a younger assistant.
            if (j + 1 <= half) {
                ndp[j + 1] = min(ndp[j + 1], dp[j] + X[i]);
            }

            // Use pilot i as an assistant for an already chosen older captain.
            if (j > 0) {
                ndp[j - 1] = min(ndp[j - 1], dp[j] + Y[i]);
            }
        }

        dp.swap(ndp);
    }

    cout << dp[0] << '\n';
    return 0;
}
