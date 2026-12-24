#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, S, M, L;
    if (!(cin >> N >> S >> M >> L)) return 0;
    const int MAXE = 130;
    const long long INF = (1LL << 60);
    vector<long long> dp(MAXE + 1, INF);
    dp[0] = 0;
    int pk[3] = {6, 8, 12};
    int pc[3] = {S, M, L};
    for (int i = 0; i <= MAXE; ++i) {
        if (dp[i] == INF) continue;
        for (int k = 0; k < 3; ++k) {
            if (i + pk[k] <= MAXE) dp[i + pk[k]] = min(dp[i + pk[k]], dp[i] + pc[k]);
        }
    }
    long long ans = INF;
    for (int i = N; i <= MAXE; ++i) ans = min(ans, dp[i]);
    cout << ans << "\n";
    return 0;
}
