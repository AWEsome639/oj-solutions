#include <bits/stdc++.h>
using namespace std;

int val[55][55];
int dp[2][55][55];

int main() {
    int m, n;
    if (scanf("%d %d", &m, &n) != 2) return 0;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < n; ++j) scanf("%d", &val[i][j]);

    const int NEG = -1000000000;
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) dp[0][i][j] = NEG;
    dp[0][0][0] = val[0][0];

    int total = m + n - 2;
    for (int t = 1; t <= total; ++t) {
        int cur = t & 1, pre = cur ^ 1;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < m; ++j) dp[cur][i][j] = NEG;
        for (int i = 0; i < m; ++i) {
            int y1 = t - i;
            if (y1 < 0 || y1 >= n) continue;
            for (int j = 0; j < m; ++j) {
                int y2 = t - j;
                if (y2 < 0 || y2 >= n) continue;
                int best = NEG;
                for (int di = 0; di < 2; ++di) {
                    int pi = i - di;
                    if (pi < 0) continue;
                    for (int dj = 0; dj < 2; ++dj) {
                        int pj = j - dj;
                        if (pj < 0) continue;
                        if (dp[pre][pi][pj] > best) best = dp[pre][pi][pj];
                    }
                }
                if (best == NEG) continue;
                int add = val[i][y1] + (i == j ? 0 : val[j][y2]);
                dp[cur][i][j] = best + add;
            }
        }
    }

    printf("%d\n", dp[total & 1][m - 1][m - 1]);
    return 0;
}
