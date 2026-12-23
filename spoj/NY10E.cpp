#include <bits/stdc++.h>
using namespace std;

int main() {
    int P;
    if (!(cin >> P)) return 0;

    while (P--) {
        int id, N;
        cin >> id >> N;

        // dp[d] = number of valid sequences of current length ending with digit d
        long long dp[10];
        for (int d = 0; d < 10; ++d) dp[d] = 1;

        for (int len = 2; len <= N; ++len) {
            long long ndp[10];
            long long prefix = 0;

            for (int d = 0; d < 10; ++d) {
                prefix += dp[d];
                ndp[d] = prefix;
            }

            for (int d = 0; d < 10; ++d) dp[d] = ndp[d];
        }

        long long ans = 0;
        for (int d = 0; d < 10; ++d) ans += dp[d];

        cout << id << ' ' << ans << '\n';
    }

    return 0;
}
