#include <bits/stdc++.h>
using namespace std;

// ABC442 F - Diagonal Separation 2
// Final grid must have: row i white exactly on columns 1..r_i, and column j
// white exactly on rows 1..c_j. Both together mean the white cells form a
// Young diagram in the top-left corner, i.e. r_1 >= r_2 >= ... >= r_N.
// Repainting cost of row i with length r
//   = (blacks in prefix r) + (whites in suffix) = r + W_i - 2 * W_i(r).
// DP over rows with suffix minima: O(N^2) time, O(N) memory. N <= 5000.

typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> s(n);
    vector<int> W(n, 0);
    for (int i = 0; i < n; i++) {
        char buf[5005];
        scanf("%s", buf);
        s[i] = buf;
        int acc = 0;
        for (int j = 0; j < n; j++) if (s[i][j] == '.') acc++;
        W[i] = acc;
    }
    const ll INF = (ll)4e18;
    vector<ll> dp(n + 1, 0), ndp(n + 1, 0), suf(n + 2, INF);
    for (int i = 0; i < n; i++) {
        suf[n + 1] = INF;
        for (int r = n; r >= 0; r--) suf[r] = min(dp[r], suf[r + 1]);
        int acc = 0;
        for (int r = 0; r <= n; r++) {
            if (r > 0 && s[i][r - 1] == '.') acc++;
            ll cost = (ll)r + W[i] - 2LL * acc;
            ndp[r] = cost + suf[r];
        }
        dp.swap(ndp);
    }
    ll ans = INF;
    for (int r = 0; r <= n; r++) ans = min(ans, dp[r]);
    printf("%lld\n", ans);
    return 0;
}
