#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    int tc = 0;
    /* read until the terminating single 0 */
    while (scanf("%d", &n) == 1 && n != 0) {
        vector<long long> outSum(n, 0);
        vector<long long> inSum(n, 0);
        long long total = 0;   /* amount of cash needed before reduction */

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                long long x;
                scanf("%lld", &x);
                outSum[i] += x;   /* bank i owes this much in total */
                inSum[j] += x;    /* bank j is owed this much in total */
                total += x;
            }
        }

        /* minimum cash equals the sum of all positive net outflows */
        long long need = 0;
        for (int i = 0; i < n; i++) {
            long long net = outSum[i] - inSum[i];
            if (net > 0) {
                need += net;
            }
        }

        tc++;
        printf("%d. %lld %lld\n", tc, total, need);
    }
    return 0;
}
