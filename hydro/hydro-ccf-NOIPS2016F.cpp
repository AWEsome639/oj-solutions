#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-6;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<double> x(n), y(n);
        for (int i = 0; i < n; ++i) {
            cin >> x[i] >> y[i];
        }

        vector<vector<int>> lineMask(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                // solve for a,b: y_i = a*x_i^2 + b*x_i, y_j = a*x_j^2 + b*x_j
                double xi = x[i], yi = y[i];
                double xj = x[j], yj = y[j];
                // determinant: xi*xj*(xj - xi)
                double den = xi * xj * (xi - xj);
                if (fabs(den) < 1e-12) continue; // same x, cannot form parabola through origin
                double a = (yi * xj - yj * xi) / den;
                double b = (yi - a * xi * xi) / xi;
                if (a >= -1e-9) continue; // need strictly negative a
                int mask = 0;
                for (int k = 0; k < n; ++k) {
                    double val = a * x[k] * x[k] + b * x[k];
                    if (fabs(val - y[k]) < EPS) {
                        mask |= (1 << k);
                    }
                }
                lineMask[i][j] = mask;
                lineMask[j][i] = mask;
            }
        }

        vector<int> dp(1 << n, 100);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (dp[mask] >= 100) continue;
            // find first uncovered pig
            int first = -1;
            for (int i = 0; i < n; ++i) {
                if (!(mask & (1 << i))) {
                    first = i;
                    break;
                }
            }
            if (first == -1) continue;
            // option: single pig
            dp[mask | (1 << first)] = min(dp[mask | (1 << first)], dp[mask] + 1);
            // option: parabola with any other uncovered pig
            for (int j = first + 1; j < n; ++j) {
                if (!(mask & (1 << j))) {
                    int lm = lineMask[first][j];
                    if (lm != 0) {
                        dp[mask | lm] = min(dp[mask | lm], dp[mask] + 1);
                    }
                }
            }
        }

        cout << dp[(1 << n) - 1] << '\n';
    }

    return 0;
}
