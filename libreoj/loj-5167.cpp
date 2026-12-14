#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

// count non-decreasing digit positive integers <= x (decimal string)
long long countLE(const string &x) {
    int len = (int)x.size();
    // numbers with fewer digits: digits 1..9 non-decreasing, length l
    // count = C(l + 8, 8)
    long long ans = 0;
    for (int l = 1; l < len; l++) {
        // C(l+8, 8)
        long long c = 1;
        for (int k = 0; k < 8; k++) c = c * (l + 8 - k) % MOD;
        long long den = 1;
        for (int k = 1; k <= 8; k++) den = den * k % MOD;
        // inverse
        long long inv = 1, base = den, e = MOD - 2;
        while (e) { if (e & 1) inv = inv * base % MOD; base = base * base % MOD; e >>= 1; }
        ans = (ans + c * inv % MOD) % MOD;
    }
    // equal length: digit DP
    // dp[pos][last][tight]; started always true for equal length, first digit >=1
    long long dp[105][11][2];
    memset(dp, 0, sizeof(dp));
    int first = x[0] - '0';
    for (int d = 1; d <= first; d++) {
        dp[0][d][d == first ? 1 : 0] = 1;
    }
    for (int i = 1; i < len; i++) {
        int lim = x[i] - '0';
        for (int last = 0; last <= 9; last++) {
            for (int tight = 0; tight < 2; tight++) {
                long long cur = dp[i-1][last][tight];
                if (!cur) continue;
                int up = tight ? lim : 9;
                for (int d = last; d <= up; d++) {
                    int nt = tight && (d == up);
                    dp[i][d][nt] = (dp[i][d][nt] + cur) % MOD;
                }
            }
        }
    }
    for (int last = 0; last <= 9; last++)
        for (int tight = 0; tight < 2; tight++)
            ans = (ans + dp[len-1][last][tight]) % MOD;
    return ans;
}

string decrement(string s) {
    int i = (int)s.size() - 1;
    while (i >= 0 && s[i] == '0') { s[i] = '9'; i--; }
    s[i]--;
    int z = 0;
    while (z + 1 < (int)s.size() && s[z] == '0') z++;
    return s.substr(z);
}

int main() {
    string L, R;
    cin >> L >> R;
    long long ans = (countLE(R) - countLE(decrement(L)) % MOD + MOD) % MOD;
    cout << ans << endl;
    return 0;
}
// Time: O(len*10*10), Memory: O(len*10*2)
