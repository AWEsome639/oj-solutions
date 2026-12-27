#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, n;
    if (!(cin >> k >> n)) return 0;

    vector<long long> P(n, 0);
    vector<int> pre(n, 0);

    for (int i = 0; i < n; ++i) {
        long long p;
        cin >> p;
        P[i] = p;
        int m = 0;
        long long x;
        while (cin >> x) {
            if (x == 0) break;
            int idx = (int)x - 1;
            if (idx >= 0 && idx < n) m |= (1 << idx);
        }
        pre[i] = m;
    }

    int total = 1 << n;
    vector<double> dp(total, 0.0), ndp(total, 0.0);

    // dp[mask] = expected score when treasures in mask are already eaten
    // and there are 0 rounds left. Then iterate rounds from 1 to k.
    for (int r = 0; r < k; ++r) {
        for (int mask = 0; mask < total; ++mask) {
            double sum = 0.0;
            double base = dp[mask];
            for (int i = 0; i < n; ++i) {
                if ((mask & pre[i]) == pre[i]) {
                    double take = (double)P[i] + dp[mask | (1 << i)];
                    sum += (take > base ? take : base);
                } else {
                    sum += base;
                }
            }
            ndp[mask] = sum / (double)n;
        }
        dp.swap(ndp);
    }

    printf("%.6f\n", dp[0]);
    return 0;
}
