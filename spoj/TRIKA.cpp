#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, X, Y;
    if (scanf("%d %d %d %d", &N, &M, &X, &Y) != 4) return 0;
    int P[21][21];
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++)
            scanf("%d", &P[i][j]);
    const int INF = 1000000000;
    int dp[22][22];
    for (int i = 0; i <= N + 1; i++)
        for (int j = 0; j <= M + 1; j++) dp[i][j] = INF;
    for (int i = N; i >= X; i--) {
        for (int j = M; j >= Y; j--) {
            if (i == N && j == M) dp[i][j] = P[i][j];
            else dp[i][j] = P[i][j] + min(dp[i + 1][j], dp[i][j + 1]);
        }
    }
    int finalPower = 2 * P[X][Y] - dp[X][Y];
    if (finalPower >= 0) printf("Y %d\n", finalPower);
    else printf("N\n");
    return 0;
}
