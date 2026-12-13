#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    string s;
    cin >> s;
    int m = s.size();
    vector<vector<string>> groups(k);
    for (int i = 0; i < k; i++) {
        int a;
        cin >> a;
        groups[i].resize(a);
        for (int j = 0; j < a; j++) cin >> groups[i][j];
    }
    vector<long long> dp(m + 1, 1); // empty string matches at every start
    for (int i = 0; i < k; i++) {
        vector<long long> ndp(m + 1, 0);
        for (const string& w : groups[i]) {
            int L = w.size();
            for (int j = L; j <= m; j++) {
                bool ok = true;
                for (int t = 0; t < L; t++) {
                    if (s[j - L + t] != w[t]) { ok = false; break; }
                }
                if (ok) ndp[j] = (ndp[j] + dp[j - L]) % MOD;
            }
        }
        dp.swap(ndp);
    }
    long long ans = 0;
    for (int j = 0; j <= m; j++) ans = (ans + dp[j]) % MOD;
    cout << ans << "\n";
    return 0;
}
// Time: O(k * |s| * a * L), Memory: O(|s|)
