#include <bits/stdc++.h>
using namespace std;

// DP[mask][mod] = number of ways to use digits in mask, current mod value is mod
// mask: bitmask of used digits, up to 2^10 = 1024
// mod: remainder modulo d, up to 1000

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        string s;
        int d;
        cin >> s >> d;
        int n = s.size();

        vector<int> digits(n);
        for (int i = 0; i < n; ++i) digits[i] = s[i] - '0';

        // Count of each digit for duplicate handling
        vector<int> cnt(10, 0);
        for (int x : digits) cnt[x]++;

        // DP
        int N = 1 << n;
        vector<vector<long long>> dp(N, vector<long long>(d, 0));
        dp[0][0] = 1;

        for (int mask = 0; mask < N; ++mask) {
            for (int mod = 0; mod < d; ++mod) {
                if (dp[mask][mod] == 0) continue;
                // Try to add a digit at next position
                // To avoid duplicate permutations, only use the first unused occurrence of each digit
                vector<bool> used_digit(10, false);
                for (int i = 0; i < n; ++i) {
                    if (mask & (1 << i)) continue; // already used
                    if (used_digit[digits[i]]) continue; // already tried this digit at this position
                    used_digit[digits[i]] = true;
                    int nmask = mask | (1 << i);
                    int nmod = (mod * 10 + digits[i]) % d;
                    dp[nmask][nmod] += dp[mask][mod];
                }
            }
        }

        // Now, dp[full][0] is the answer, but we need to divide by the factorials of duplicate digits
        long long ans = dp[N-1][0];
        cout << ans << '\n';
    }
    return 0;
}
