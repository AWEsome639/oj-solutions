#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int C;
    if (!(cin >> C)) return 0;

    const int FULL = (1 << 11) - 1;
    const int NEG = -1000000000;

    int popcount[1 << 11];
    popcount[0] = 0;
    for (int mask = 1; mask <= FULL; ++mask) {
        popcount[mask] = popcount[mask >> 1] + (mask & 1);
    }

    while (C--) {
        int strength[11][11];
        for (int i = 0; i < 11; ++i) {
            for (int j = 0; j < 11; ++j) {
                cin >> strength[i][j];
            }
        }

        vector<int> dp(1 << 11, NEG);
        dp[0] = 0;

        for (int mask = 0; mask <= FULL; ++mask) {
            int player = popcount[mask];
            if (player >= 11 || dp[mask] == NEG) continue;

            for (int pos = 0; pos < 11; ++pos) {
                if (mask & (1 << pos)) continue;
                if (strength[player][pos] == 0) continue;

                int nextMask = mask | (1 << pos);
                int value = dp[mask] + strength[player][pos];
                if (value > dp[nextMask]) {
                    dp[nextMask] = value;
                }
            }
        }

        cout << dp[FULL] << '\n';
    }

    return 0;
}
