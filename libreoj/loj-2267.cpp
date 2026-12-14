#include <bits/stdc++.h>
using namespace std;

typedef double ld;

static ld normal_cdf(ld z) {
    return 0.5 * (1.0 + erf(z / sqrt(2.0)));
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int X, Y;
        scanf("%d %d", &X, &Y);
        int R = Y * (X - 1);
        vector<ld> dp(R + 1, 0.0);
        dp[0] = 1.0;
        if (Y <= 800) {
            for (int die = 0; die < Y; die++) {
                vector<ld> pref(R + 1, 0.0);
                pref[0] = dp[0];
                for (int s = 1; s <= R; s++) pref[s] = pref[s - 1] + dp[s];
                vector<ld> ndp(R + 1, 0.0);
                for (int s = 0; s <= R; s++) {
                    ld sum = pref[s];
                    if (s - X >= 0) sum -= pref[s - X];
                    ndp[s] = sum / (ld)X;
                }
                dp.swap(ndp);
            }
        }
        ld mu = (ld)Y * (X - 1) / 2.0;
        ld var = (ld)Y * ((ld)X * X - 1.0) / 12.0;
        ld sigma = sqrt(var);
        for (int q = 0; q < 10; q++) {
            int A, B;
            scanf("%d %d", &A, &B);
            ld ans;
            if (Y <= 800) {
                ans = 0.0;
                for (int s = A; s <= B; s++) ans += dp[s];
            } else {
                ld hi = normal_cdf(((ld)B + 0.5 - mu) / sigma);
                ld lo = normal_cdf(((ld)A - 0.5 - mu) / sigma);
                ans = hi - lo;
            }
            if (ans < 0.0) ans = 0.0;
            if (ans > 1.0) ans = 1.0;
            printf("%.6f\n", ans);
        }
    }
    return 0;
}
// Time: O(T * Y^2 * X), Memory: O(Y * X)
