#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 60);
static ll dp[105][105];
int main() {
    int n;
    string out;
    while (scanf("%d", &n) == 1) {
        vector<int> a(n);
        vector<ll> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) { scanf("%d", &a[i]); pref[i + 1] = pref[i] + a[i]; }
        for (int i = 0; i < n; ++i) dp[i][i] = 0;
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                ll best = INF;
                for (int k = i; k < j; ++k) {
                    ll leftColor = (pref[k + 1] - pref[i]) % 100;
                    ll rightColor = (pref[j + 1] - pref[k + 1]) % 100;
                    ll cand = dp[i][k] + dp[k + 1][j] + leftColor * rightColor;
                    if (cand < best) best = cand;
                }
                dp[i][j] = best;
            }
        }
        out += to_string(n == 0 ? 0 : dp[0][n - 1]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
