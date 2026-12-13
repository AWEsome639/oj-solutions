#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    double t;
    cin >> n >> t;
    vector<double> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    vector<double> dp(n + 1, 1e18);
    dp[n] = 0.0;
    for (int i = n - 1; i >= 0; --i) {
        double denom = 1.0 - p[i + 1];
        double Q = 1.0, Sq = 0.0, R = 0.0, F = 0.0;
        for (int j = i + 1; j <= n; ++j) {
            double q = Q * p[j];
            R += Sq + q;
            Sq += q;
            Q *= (1.0 - p[j]);
            if (j >= i + 2) F += q * dp[j - 1];
            double val = ((j - i) + t + R + Q * dp[j] + F) / denom;
            if (val < dp[i]) dp[i] = val;
        }
    }
    cout << fixed << setprecision(12) << dp[0] << '\n';
    return 0;
}
// Time: O(n^2), Memory: O(n)
