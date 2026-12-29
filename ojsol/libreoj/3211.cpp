// LOJ #3211 「CSP-S 2019」Emiya 家今天的饭
// total = prod_i (1 + s_i) - 1; subtract bad schemes where some ingredient appears > half.
// Bad events for distinct ingredients are disjoint; per ingredient DP on balance d = #j - #non-j.
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    FILE *f = fopen("meal.in", "r");
    if (f) { fclose(f); freopen("meal.in", "r", stdin); freopen("meal.out", "w", stdout); }
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<long long>> a(n, vector<long long>(m));
    vector<long long> s(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> a[i][j];
            s[i] = (s[i] + a[i][j]) % MOD;
        }
    }

    long long total = 1;
    for (int i = 0; i < n; ++i) total = total * ((1 + s[i]) % MOD) % MOD;
    total = (total - 1 + MOD) % MOD;

    int off = n;
    int sz = 2 * n + 1;
    long long bad = 0;

    for (int j = 0; j < m; ++j) {
        vector<long long> dp(sz, 0);
        dp[off] = 1;
        for (int i = 0; i < n; ++i) {
            vector<long long> ndp(sz, 0);
            long long aj = a[i][j] % MOD;
            long long nonj = (s[i] - aj + MOD) % MOD;
            for (int d = -i; d <= i; ++d) {
                long long val = dp[d + off];
                if (!val) continue;
                // skip this method
                ndp[d + off] = (ndp[d + off] + val) % MOD;
                // choose ingredient j
                ndp[d + 1 + off] = (ndp[d + 1 + off] + val * aj) % MOD;
                // choose another ingredient
                ndp[d - 1 + off] = (ndp[d - 1 + off] + val * nonj) % MOD;
            }
            dp.swap(ndp);
        }
        for (int d = 1; d <= n; ++d) bad = (bad + dp[d + off]) % MOD;
    }

    long long ans = (total - bad + MOD) % MOD;
    cout << ans << '\n';
    return 0;
}
