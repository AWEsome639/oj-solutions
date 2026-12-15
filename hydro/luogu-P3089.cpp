#include <bits/stdc++.h>
using namespace std;

long long solveDirection(vector<pair<long long, long long>> pts) {
    sort(pts.begin(), pts.end());
    int n = (int)pts.size();

    vector<long long> x(n), p(n);
    for (int i = 0; i < n; i++) {
        x[i] = pts[i].first;
        p[i] = pts[i].second;
    }

    // dp[i][j]: best score of a valid sequence whose last jump is i -> j
    vector<vector<long long>> dp(n, vector<long long>(n, 0));

    long long ans = 0;

    for (int i = 0; i < n; i++) {
        ans = max(ans, p[i]);

        long long best = p[i];
        int k = i - 1;

        for (int j = i + 1; j < n; j++) {
            long long need = x[j] - x[i];

            while (k >= 0 && x[i] - x[k] <= need) {
                best = max(best, dp[k][i]);
                k--;
            }

            dp[i][j] = best + p[j];
            ans = max(ans, dp[i][j]);
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<long long, long long>> pts(n);
    for (int i = 0; i < n; i++) {
        cin >> pts[i].first >> pts[i].second;
    }

    sort(pts.begin(), pts.end());

    long long ans = solveDirection(pts);

    // Reverse the direction by negating coordinates.
    vector<pair<long long, long long>> reversedPts;
    reversedPts.reserve(n);
    for (int i = n - 1; i >= 0; i--) {
        reversedPts.push_back(make_pair(-pts[i].first, pts[i].second));
    }

    ans = max(ans, solveDirection(reversedPts));

    cout << ans << '\n';
    return 0;
}
