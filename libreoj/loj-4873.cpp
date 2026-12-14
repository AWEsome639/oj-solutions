#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, c;
    cin >> n >> c;
    vector<ll> a(n), w(n);
    int maxW = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> w[i];
        maxW = max(maxW, (int)w[i]);
    }
    const ll NEG = -(1LL << 60);
    vector<ll> dp(maxW + 1, NEG);
    ll G = NEG;
    int i = n - 1;
    while (i >= 0) {
        int j = i;
        while (j >= 0 && a[j] == a[i]) --j;
        vector<pair<int, ll>> upd;
        for (int k = j + 1; k <= i; ++k) {
            ll best = max(G - c, dp[w[k]]);
            ll cand = a[k] + (best < 0 ? 0 : best);
            upd.push_back({(int)w[k], cand});
        }
        for (auto &pr : upd) {
            dp[pr.first] = max(dp[pr.first], pr.second);
            G = max(G, pr.second);
        }
        i = j;
    }
    cout << G << "\n";
    return 0;
}
// Time: O(n + maxW), Memory: O(n + maxW)
