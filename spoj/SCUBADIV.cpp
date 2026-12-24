#include <bits/stdc++.h>
using namespace std;
int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    const int INF = 1000000000;
    while (C--) {
        int t, a;
        scanf("%d %d", &t, &a);
        int n;
        scanf("%d", &n);
        vector<vector<int>> dp(t + 1, vector<int>(a + 1, INF));
        dp[0][0] = 0;
        for (int q = 0; q < n; ++q) {
            int ti, ai, wi;
            scanf("%d %d %d", &ti, &ai, &wi);
            for (int i = t; i >= 0; --i) {
                for (int j = a; j >= 0; --j) {
                    if (dp[i][j] == INF) continue;
                    int ni = min(t, i + ti), nj = min(a, j + ai);
                    int nv = dp[i][j] + wi;
                    if (nv < dp[ni][nj]) dp[ni][nj] = nv;
                }
            }
        }
        printf("%d\n", dp[t][a]);
    }
    return 0;
}
