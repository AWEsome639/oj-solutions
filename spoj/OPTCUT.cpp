#include <bits/stdc++.h>
using namespace std;
static long long dp[2005][2005];
static int optk[2005][2005];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    if (!(cin >> n)) return 0;
    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long a; cin >> a;
        pre[i] = pre[i - 1] + a;
    }
    if (n <= 1) { cout << 0 << "\n"; return 0; }
    for (int i = 1; i <= n; i++) {
        dp[i][i] = 0;
        optk[i][i] = i;
    }
    const long long INF = (long long)4e18;
    for (int len = 2; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            int lo = optk[l][r - 1];
            int hi = optk[l + 1][r];
            if (lo < l) lo = l;
            if (hi > r - 1) hi = r - 1;
            if (lo > hi) { lo = l; hi = r - 1; }
            long long best = INF;
            int bestk = lo;
            for (int k = lo; k <= hi; k++) {
                long long val = dp[l][k] + dp[k + 1][r];
                if (val < best) { best = val; bestk = k; }
            }
            dp[l][r] = best + (pre[r] - pre[l - 1]);
            optk[l][r] = bestk;
        }
    }
    cout << dp[1][n] << "\n";
    return 0;
}
