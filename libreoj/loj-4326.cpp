#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> c(m + 2, 0);
    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        c[x]++;
    }
    // state (a, b): a = triples started at x-2, b = triples started at x-1
    map<pair<int,int>, ll> dp;
    dp[{0, 0}] = 1;
    for (int x = 1; x <= m; x++) {
        map<pair<int,int>, ll> ndp;
        for (auto &pr : dp) {
            int a = pr.first.first;
            int b = pr.first.second;
            ll ways = pr.second;
            int rem = c[x] - a - b;
            if (rem < 0) continue;
            for (int t = 0; t <= rem; t++) {
                if ((rem - t) % 3 != 0) continue;
                pair<int,int> key = {b, t};
                ndp[key] = (ndp[key] + ways) % MOD;
            }
        }
        dp.swap(ndp);
    }
    ll ans = dp[{0, 0}];
    printf("%lld\n", ans);
    return 0;
}
// Time: O(m * S^2), Memory: O(S^2)
