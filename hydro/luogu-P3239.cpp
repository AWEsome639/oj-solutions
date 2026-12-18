#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, r;
        scanf("%d %d", &n, &r);
        vector<double> p(n + 1), dmg(n + 1);
        for (int i = 1; i <= n; ++i) scanf("%lf %lf", &p[i], &dmg[i]);

        /* dp[j]: probability that among processed cards exactly j have fired */
        vector<double> dp(r + 1, 0.0), ndp(r + 1, 0.0), pw(r + 1);
        dp[0] = 1.0;
        double ans = 0.0;

        for (int i = 1; i <= n; ++i) {
            double q = 1.0 - p[i];
            /* pw[k] = q^k, probability of failing k independent chances */
            pw[0] = 1.0;
            for (int k = 1; k <= r; ++k) pw[k] = pw[k - 1] * q;

            fill(ndp.begin(), ndp.end(), 0.0);
            for (int j = 0; j <= r; ++j) {
                double cur = dp[j];
                if (cur == 0.0) continue;
                int chances = r - j;              /* remaining chances for card i */
                double fail = pw[chances];        /* never fires in all chances */
                double suc = 1.0 - fail;          /* fires at least once */

                ans += cur * suc * dmg[i];        /* expected damage from card i */
                ndp[j] += cur * fail;
                if (j + 1 <= r) ndp[j + 1] += cur * suc;
            }
            dp.swap(ndp);
        }

        printf("%.10f\n", ans);
    }
    return 0;
}
