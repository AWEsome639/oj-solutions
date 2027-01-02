#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    scanf("%d", &N);
    vector<double> X(N), Y(N);
    for (int i = 0; i < N; i++) scanf("%lf %lf", &X[i], &Y[i]);
    const int CAP = 35;
    vector<vector<double>> dp(N, vector<double>(CAP + 1, 1e18));
    dp[0][0] = 0.0;
    for (int i = 0; i < N; i++) {
        for (int c = 0; c <= CAP; c++) {
            double cur = dp[i][c];
            if (cur >= 1e18) continue;
            int maxd = min(CAP - c + 1, N - 1 - i);
            for (int d = 1; d <= maxd; d++) {
                int nc = c + d - 1;
                if (nc > CAP) break;
                double dd = hypot(X[i + d] - X[i], Y[i + d] - Y[i]);
                if (cur + dd < dp[i + d][nc]) dp[i + d][nc] = cur + dd;
            }
        }
    }
    double ans = 1e18;
    for (int c = 0; c <= CAP; c++) {
        double pen = (c == 0 ? 0.0 : ldexp(1.0, c - 1));
        ans = min(ans, dp[N - 1][c] + pen);
    }
    printf("%.15f\n", ans);
    return 0;
}
