#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    int S = 0;
    for (int i = 0; i < n; ++i) { cin >> a[i]; S += a[i]; }
    sort(a.begin(), a.end());
    vector<int> dp(S + 1, 0);
    dp[0] = 1;
    int cur = 0;
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        for (int s = cur; s >= 0; --s) {
            if (dp[s] && x <= s + 1) {
                dp[s + x] += dp[s];
                if (dp[s + x] >= MOD) dp[s + x] -= MOD;
            }
        }
        cur += x;
    }
    long long ans = 0;
    for (int s = 1; s <= S; ++s) { ans += dp[s]; if (ans >= MOD) ans -= MOD; }
    cout << ans << '\n';
    return 0;
}
// Time: O(n * sum a_i), Memory: O(sum a_i)
