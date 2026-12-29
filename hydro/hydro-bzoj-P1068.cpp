#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    if (!(cin >> s)) return 0;
    int n = (int)s.size();
    const int INF = 1000000;
    vector<vector<int>> H(n, vector<int>(n, INF));
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            int L = r - l + 1;
            vector<int> dp(L + 1, INF);
            dp[0] = 0;
            for (int d = 0; d < L; d++) {
                if (dp[d] >= INF) continue;
                if (dp[d] + 1 < dp[d + 1]) dp[d + 1] = dp[d] + 1;
                if (d > 0 && 2 * d <= L) {
                    if (s.compare(l, d, s, l + d, d) == 0) {
                        if (dp[d] + 1 < dp[2 * d]) dp[2 * d] = dp[d] + 1;
                    }
                }
            }
            H[l][r] = dp[L];
        }
    }
    vector<vector<int>> F(n, vector<int>(n, INF));
    for (int len = 1; len <= n; len++) {
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            int best = H[l][r];
            for (int k = l + 1; k <= r; k++) {
                best = min(best, H[l][k - 1] + 1 + F[k][r]);
            }
            F[l][r] = best;
        }
    }
    cout << F[0][n - 1] << "\n";
    return 0;
}
