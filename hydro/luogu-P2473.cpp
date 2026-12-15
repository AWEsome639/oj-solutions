#include <bits/stdc++.h>

using namespace std;

int main() {
    int k, n;
    if (scanf("%d %d", &k, &n) != 2) return 0;

    vector<long long> p(n);
    vector<int> req(n, 0);  // bitmask of prerequisite treasures
    for (int i = 0; i < n; i++) {
        long long x;
        scanf("%lld", &x);
        p[i] = x;
        int t;
        while (scanf("%d", &t) == 1) {
            if (t == 0) break;
            req[i] |= 1 << (t - 1);
        }
    }

    int full = 1 << n;
    vector<double> nxt(full, 0.0), cur(full, 0.0);  // nxt = dp[i+1], cur = dp[i]

    for (int i = k; i >= 1; i--) {
        for (int S = 0; S < full; S++) {
            double sum = 0.0;
            for (int j = 0; j < n; j++) {
                if ((req[j] & S) == req[j]) {
                    double eat = (double)p[j] + nxt[S | (1 << j)];
                    double skip = nxt[S];
                    sum += (eat > skip ? eat : skip);
                } else {
                    sum += nxt[S];
                }
            }
            cur[S] = sum / (double)n;
        }
        nxt.swap(cur);
    }

    printf("%.6f\n", nxt[0]);
    return 0;
}
