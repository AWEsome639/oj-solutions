#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, P, Z;
    int caseNo = 0;

    while (cin >> N >> P >> Z) {
        if (N == 0 && P == 0 && Z == 0) break;

        ++caseNo;

        int totalMasks = 1 << N;
        vector<int> weight(totalMasks, -1);

        for (int q = 0; q < Z; ++q) {
            int mask = 0;
            bool valid = true;

            for (int j = 0; j < P; ++j) {
                int x;
                cin >> x;
                --x;

                if (x < 0 || x >= N) {
                    valid = false;
                } else {
                    int bit = 1 << x;
                    if (mask & bit) valid = false;
                    mask |= bit;
                }
            }

            int score;
            cin >> score;

            if (valid && score > weight[mask]) {
                weight[mask] = score;
            }
        }

        if (P <= 0 || P > N || N % P != 0) {
            cout << "Case " << caseNo << ": -1\n";
            continue;
        }

        vector<int> edges[15];

        for (int mask = 1; mask < totalMasks; ++mask) {
            if (weight[mask] < 0) continue;

            for (int b = 0; b < N; ++b) {
                if (mask & (1 << b)) {
                    edges[b].push_back(mask);
                    break;
                }
            }
        }

        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] < 0) continue;

            int firstFree = 0;
            while (firstFree < N && (mask & (1 << firstFree))) {
                ++firstFree;
            }

            if (firstFree == N) continue;

            for (int edge : edges[firstFree]) {
                if ((mask & edge) == 0) {
                    int nextMask = mask | edge;
                    int nextScore = dp[mask] + weight[edge];
                    if (nextScore > dp[nextMask]) {
                        dp[nextMask] = nextScore;
                    }
                }
            }
        }

        cout << "Case " << caseNo << ": " << dp[totalMasks - 1] << "\n";
    }

    return 0;
}
