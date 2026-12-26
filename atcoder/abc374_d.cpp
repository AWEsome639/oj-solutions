#include <bits/stdc++.h>
using namespace std;

int N;
double S, T;
double A[6], B[6], C[6], D[6];
double dp[1 << 6][6][2];
double len[6];

double dist(double x1, double y1, double x2, double y2) {
    double dx = x1 - x2, dy = y1 - y2;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    cin >> N >> S >> T;
    for (int i = 0; i < N; i++) {
        cin >> A[i] >> B[i] >> C[i] >> D[i];
        len[i] = dist(A[i], B[i], C[i], D[i]);
    }
    for (int mask = 0; mask < (1 << N); mask++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < 2; j++)
                dp[mask][i][j] = 1e18;
    for (int i = 0; i < N; i++) {
        double t0 = dist(0, 0, A[i], B[i]) / S + len[i] / T;
        double t1 = dist(0, 0, C[i], D[i]) / S + len[i] / T;
        dp[1 << i][i][0] = t0;
        dp[1 << i][i][1] = t1;
    }
    for (int mask = 1; mask < (1 << N); mask++) {
        for (int i = 0; i < N; i++) {
            if (!(mask & (1 << i))) continue;
            for (int j = 0; j < 2; j++) {
                if (dp[mask][i][j] > 1e17) continue;
                double ex = (j == 0 ? C[i] : A[i]);
                double ey = (j == 0 ? D[i] : B[i]);
                for (int k = 0; k < N; k++) {
                    if (mask & (1 << k)) continue;
                    double t0 = dist(ex, ey, A[k], B[k]) / S + len[k] / T;
                    double t1 = dist(ex, ey, C[k], D[k]) / S + len[k] / T;
                    int nmask = mask | (1 << k);
                    dp[nmask][k][0] = min(dp[nmask][k][0], dp[mask][i][j] + t0);
                    dp[nmask][k][1] = min(dp[nmask][k][1], dp[mask][i][j] + t1);
                }
            }
        }
    }
    double ans = 1e18;
    int full = (1 << N) - 1;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < 2; j++)
            ans = min(ans, dp[full][i][j]);
    cout << fixed << setprecision(15) << ans << endl;
    return 0;
}
