#include <bits/stdc++.h>
using namespace std;

static const int INF = 1000000000;

int main() {
    int n, T;
    while (scanf("%d %d", &n, &T) == 2) {
        if (n == 0 && T == 0) break;
        vector<vector<int>> tm(n, vector<int>(n));
        vector<vector<int>> toll(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) scanf("%d", &tm[i][j]);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) scanf("%d", &toll[i][j]);

        vector<vector<int>> dp(T + 1, vector<int>(n, INF));
        dp[0][0] = 0;
        for (int t = 0; t <= T; t++) {
            for (int v = 0; v < n; v++) {
                if (dp[t][v] >= INF) continue;
                for (int u = 0; u < n; u++) {
                    if (u == v) continue;
                    int nt = t + tm[v][u];
                    if (nt <= T) {
                        int nc = dp[t][v] + toll[v][u];
                        if (nc < dp[nt][u]) dp[nt][u] = nc;
                    }
                }
            }
        }
        int bestCost = INF, bestTime = -1;
        for (int t = 0; t <= T; t++) {
            if (dp[t][n - 1] < bestCost) {
                bestCost = dp[t][n - 1];
                bestTime = t;
            }
        }
        printf("%d %d\n", bestCost, bestTime);
    }
    return 0;
}
