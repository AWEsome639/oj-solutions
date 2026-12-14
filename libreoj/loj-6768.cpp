#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long gcd(long long a, long long b) { while (b) { long long t=a%b; a=b; b=t; } return a; }

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, m; long long k;
    cin >> n >> m >> k;
    long long ans = 0;
    vector<vector<long long>> dp(n+1, vector<long long>(m+1, 0));
    for (int s = n; s <= m; ++s) {
        vector<int> D;
        for (int a = 1; a <= s; ++a) {
            long long g = gcd((long long)a, k);
            long long d = a / g;
            if ((long long)s % d == 0) D.push_back(a);
        }
        for (int c=0;c<=n;++c) fill(dp[c].begin(), dp[c].end(), 0);
        dp[0][0] = 1;
        for (int v : D) {
            for (int c=1;c<=n;++c) {
                for (int sum=v;sum<=s;++sum) {
                    dp[c][sum] = (dp[c][sum] + dp[c-1][sum-v]) % MOD;
                }
            }
        }
        ans = (ans + dp[n][s]) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(m*n*d), d = average number of allowed divisors per sum; Memory: O(n*m)
