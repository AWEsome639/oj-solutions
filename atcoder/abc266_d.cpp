#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    const long long NEG = -(1LL << 62);
    // dp[j] = max total size achievable being at coordinate j at current time
    long long dp[5];
    for (int j = 0; j < 5; j++) dp[j] = NEG;
    dp[0] = 0;

    int prevT = 0;
    for (int i = 0; i < N; i++) {
        int T, X;
        long long A;
        cin >> T >> X >> A;

        int dt = T - prevT;
        prevT = T;

        // transition: move at most dt steps
        long long ndp[5];
        for (int j = 0; j < 5; j++) {
            long long best = NEG;
            for (int k = 0; k < 5; k++) {
                if (dp[k] == NEG) continue;
                if (abs(k - j) <= dt) {
                    if (dp[k] > best) best = dp[k];
                }
            }
            ndp[j] = best;
        }

        // catch the Snuke at coordinate X if reachable
        if (ndp[X] != NEG) {
            ndp[X] += A;
        }

        for (int j = 0; j < 5; j++) dp[j] = ndp[j];
    }

    long long ans = 0;
    for (int j = 0; j < 5; j++) {
        if (dp[j] > ans) ans = dp[j];
    }
    cout << ans << "\n";

    return 0;
}
