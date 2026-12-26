#pragma GCC optimize("O2")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 1000000009;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<int> a(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    sort(a.begin(), a.end());
    // dp[j][p]
    vector<vector<int> > dp(n + 2, vector<int>(k + 1, 0)), nd(n + 2, vector<int>(k + 1, 0));
    dp[0][0] = 1;
    for (int i = 0; i < n; i++) {
        int val = a[i];
        int maxj = min(i, n - i);
        int minj = max(0, i - (n - i)); // not strict; just scan 0..maxj
        for (int j = 0; j <= n; j++) {
            for (int p = 0; p <= k; p++) nd[j][p] = 0;
        }
        for (int j = 0; j <= maxj; j++) {
            const vector<int>& row = dp[j];
            // We'll accumulate directly into nd
            ll c1 = 2LL * j + 1;
            ll c2 = 1LL * j * j;
            for (int p = 0; p <= k; p++) {
                int v = row[p];
                if (!v) continue;
                // A + C + E : j unchanged, p + val
                if (p + val <= k) {
                    ll add = (ll)v * c1 % MOD;
                    int &ref = nd[j][p + val];
                    ref = (int)((ref + add) % MOD);
                }
                // B : j-1, p unchanged
                if (j >= 1) {
                    ll add = (ll)v * c2 % MOD;
                    int &ref = nd[j - 1][p];
                    ref = (int)((ref + add) % MOD);
                }
                // D : j+1, p + 2*val
                if (j + 1 <= n && p + 2 * val <= k) {
                    int &ref = nd[j + 1][p + 2 * val];
                    ref += v;
                    if (ref >= MOD) ref -= MOD;
                }
            }
        }
        dp.swap(nd);
        (void)minj;
    }
    printf("%d\n", dp[0][k]);
    return 0;
}
