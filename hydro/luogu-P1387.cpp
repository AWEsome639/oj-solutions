#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // dp[i][j]: max side length of an all-one square with bottom-right corner at (i, j)
    vector<vector<int> > dp(n + 1, vector<int>(m + 1, 0));
    int best = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int x;
            scanf("%d", &x);
            if (x == 1) {
                int a = dp[i - 1][j];
                int b = dp[i][j - 1];
                int c = dp[i - 1][j - 1];
                int mn = a < b ? a : b;
                if (c < mn) mn = c;
                dp[i][j] = mn + 1;
                if (dp[i][j] > best) best = dp[i][j];
            }
        }
    }

    printf("%d\n", best);
    return 0;
}
