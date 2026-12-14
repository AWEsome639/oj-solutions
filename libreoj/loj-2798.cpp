#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        pref[i + 1] = pref[i] + a[i];
    }
    vector<vector<char>> dp(n, vector<char>(n, 0));
    for (int i = 0; i < n; i++) dp[i][i] = 1;
    long long ans = 0;
    for (int i = 0; i < n; i++) ans = max(ans, a[i]);

    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int r = l + len - 1;
            // two adjacent groups
            for (int k = l; k < r; k++) {
                if (dp[l][k] && dp[k + 1][r] &&
                    pref[k + 1] - pref[l] == pref[r + 1] - pref[k + 1]) {
                    dp[l][r] = 1; break;
                }
            }
            // three groups: [l,p], [p+1,q-1], [q,r]
            if (!dp[l][r]) {
                int p = l, q = r;
                long long ls = 0, rs = 0;
                while (p <= q) {
                    if (ls < rs) { ls += a[p]; p++; }
                    else { rs += a[q]; q--; }
                    if (p - 1 >= l && q + 1 <= r && ls == rs &&
                        dp[l][p - 1] && dp[q + 1][r] && dp[p][q]) {
                        dp[l][r] = 1; break;
                    }
                }
            }
            if (dp[l][r]) ans = max(ans, pref[r + 1] - pref[l]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n^3), Memory: O(n^2)
