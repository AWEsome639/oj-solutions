#include <bits/stdc++.h>
using namespace std;

int main() {
    int d;
    if (scanf("%d", &d) != 1) return 0;
    while (d--) {
        int n, k;
        scanf("%d %d", &n, &k);
        int m = 2 * n;
        vector<char> req(m + 2, 0);
        for (int i = 0; i < k; i++) {
            int s;
            scanf("%d", &s);
            if (s >= 1 && s <= m) req[s] = 1;
        }
        vector<long long> dp(m + 2, 0), ndp(m + 2, 0);
        dp[0] = 1;
        for (int pos = 1; pos <= m; pos++) {
            fill(ndp.begin(), ndp.end(), 0);
            for (int bal = 0; bal <= m; bal++) {
                long long w = dp[bal];
                if (!w) continue;
                if (req[pos]) {
                    ndp[bal + 1] += w;
                } else {
                    ndp[bal + 1] += w;
                    if (bal > 0) ndp[bal - 1] += w;
                }
            }
            dp.swap(ndp);
        }
        printf("%lld\n", dp[0]);
    }
    return 0;
}
