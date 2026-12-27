#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        sort(a.begin(), a.end());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];
        auto cost = [&](int l, int r) -> long long {
            if (l > r) return 0;
            int mid = (l + r) / 2;
            long long med = a[mid];
            long long left = med * (mid - l) - (pref[mid] - pref[l]);
            long long right = (pref[r + 1] - pref[mid + 1]) - med * (r - mid);
            return left + right;
        };
        const long long INF = (1LL << 62);
        vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, INF));
        dp[0][0] = 0;
        for (int g = 1; g <= m; ++g) {
            for (int i = 1; i <= n; ++i) {
                for (int j = 0; j < i; ++j) {
                    if (dp[g - 1][j] == INF) continue;
                    long long c = cost(j, i - 1);
                    dp[g][i] = min(dp[g][i], dp[g - 1][j] + c);
                }
            }
        }
        cout << dp[m][n] << '\n';
    }
    return 0;
}
