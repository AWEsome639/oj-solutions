#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main() {
    ull n;
    int a, b, c;
    scanf("%llu %d %d %d", &n, &a, &b, &c);
    const ull INF = (ull)1e19;
    static ull dp[61][61][61];
    for (int i = 0; i <= a; i++)
        for (int j = 0; j <= b; j++)
            for (int k = 0; k <= c; k++) dp[i][j][k] = INF;
    dp[0][0][0] = n;
    for (int i = 0; i <= a; i++) {
        for (int j = 0; j <= b; j++) {
            for (int k = 0; k <= c; k++) {
                ull x = dp[i][j][k];
                if (x == INF) continue;
                if (i < a) dp[i + 1][j][k] = min(dp[i + 1][j][k], x / 2);
                if (j < b) dp[i][j + 1][k] = min(dp[i][j + 1][k], (x + 1) / 2);
                if (k < c) {
                    ull y = (x == 0 ? 0 : (x - 1) / 2);
                    dp[i][j][k + 1] = min(dp[i][j][k + 1], y);
                }
            }
        }
    }
    printf("%llu\n", dp[a][b][c]);
    return 0;
}
// Time: O(a*b*c), Memory: O(a*b*c)
