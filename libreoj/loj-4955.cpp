#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, F;
    long long T;
    cin >> N >> F >> T;
    vector<long long> a(N);
    for (int i = 0; i < N; i++) cin >> a[i];

    int maxS = N * (N - 1) / 2;
    const long long NEG = -(1LL << 60);
    vector<vector<long long>> dp(F + 1, vector<long long>(maxS + 1, NEG));
    dp[0][0] = 0;

    for (int i = 0; i < N; i++) {
        for (int j = F; j >= 1; j--) {
            int cost = i - (j - 1);
            if (cost < 0) continue;
            for (int s = maxS; s >= cost; s--) {
                if (dp[j - 1][s - cost] != NEG) {
                    dp[j][s] = max(dp[j][s], dp[j - 1][s - cost] + a[i]);
                }
            }
        }
    }

    int ans = -1;
    for (int s = 0; s <= maxS; s++) {
        if (dp[F][s] >= T) { ans = s; break; }
    }
    if (ans < 0) cout << "NO\n";
    else cout << ans << "\n";
    return 0;
}
// Time: O(N^2 * F), Memory: O(N * F)
