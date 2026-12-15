#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    const int INF = 1000000000;
    int dp[3] = {INF, INF, INF};

    int a;
    cin >> a;
    dp[a + 1] = 0;

    for (int i = 1; i < n; ++i) {
        cin >> a;
        int ndp[3] = {INF, INF, INF};

        for (int y = -1; y <= 1; ++y) {
            if (dp[y + 1] == INF) continue;

            for (int k = 0; k <= 3; ++k) {
                int z = a + k * y;
                if (z < y || z < -1 || z > 1) continue;
                ndp[z + 1] = min(ndp[z + 1], dp[y + 1] + k);
            }
        }

        for (int j = 0; j < 3; ++j) dp[j] = ndp[j];
    }

    int ans = min(dp[0], min(dp[1], dp[2]));

    if (ans >= INF) cout << "BRAK\n";
    else cout << ans << '\n';

    return 0;
}
