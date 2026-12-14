#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
const long long MOD = 1000000007LL;

long long dp[MAXN][MAXN]; // matched outer bracket block
long long g[MAXN][MAXN];  // unrestricted valid super sequence
long long h[MAXN][MAXN];  // star prefix + valid A (SA form)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, K;
    cin >> n >> K;
    string s;
    cin >> s;
    s = " " + s;

    auto match = [&](int p, char c) {
        return s[p] == '?' || s[p] == c;
    };

    for (int d = 1; d <= n; ++d) {
        for (int l = 1; l + d - 1 <= n; ++l) {
            int r = l + d - 1;
            if (match(l, '(') && match(r, ')') && l != r) {
                if (r == l + 1) {
                    dp[l][r] = (dp[l][r] + 1) % MOD; // ()
                } else if (r - l - 1 <= K) {
                    bool ok = true;
                    for (int i = l + 1; i < r; ++i)
                        if (!match(i, '*')) { ok = false; break; }
                    if (ok) dp[l][r] = (dp[l][r] + 1) % MOD; // (S)
                }
                // (A)
                dp[l][r] = (dp[l][r] + g[l + 1][r - 1]) % MOD;
                // (SA)
                dp[l][r] = (dp[l][r] + h[l + 1][r - 1]) % MOD;
                // (AS): suffix stars [i, r-1]
                for (int i = r - 1; i >= l + 1 && r - i <= K; --i) {
                    if (!match(i, '*')) break;
                    dp[l][r] = (dp[l][r] + g[l + 1][i - 1]) % MOD;
                }
            }
            g[l][r] = dp[l][r];
            // concatenation AB / ASB: first block [l,m], rest [m+1,r]
            if (match(l, '(')) {
                for (int m = l + 1; m < r; ++m) {
                    long long res = (g[m + 1][r] + h[m + 1][r]) % MOD;
                    g[l][r] = (g[l][r] + dp[l][m] * res) % MOD;
                }
            }
            // SA: star prefix [l, i], A = [i+1, r]
            for (int i = l; i < r && i - l + 1 <= K; ++i) {
                if (!match(i, '*')) break;
                h[l][r] = (h[l][r] + g[i + 1][r]) % MOD;
            }
        }
    }
    cout << g[1][n] << "\n";
    return 0;
}
// Time: O(n^3), Memory: O(n^2)
