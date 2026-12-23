#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n, m;
        cin >> n >> m;
        vector<unsigned long long> dp(m + 1, 1), ndp(m + 1), pref(m + 1);
        dp[0] = 0;
        for (int len = 2; len <= n; ++len) {
            pref[0] = 0;
            for (int v = 1; v <= m; ++v) pref[v] = pref[v - 1] + dp[v];
            for (int v = 1; v <= m; ++v) ndp[v] = pref[v / 2];
            ndp[0] = 0;
            dp.swap(ndp);
        }
        unsigned long long ans = 0;
        for (int v = 1; v <= m; ++v) ans += dp[v];
        cout << "Data set " << tc << ": " << n << ' ' << m << ' ' << ans << '\n';
    }
    return 0;
}
