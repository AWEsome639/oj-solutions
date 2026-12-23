#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    int caseNo = 0;
    // Process each test case until a 0 terminates the input
    while (scanf("%d", &n) == 1 && n > 0) {
        int hireCost, salary, fireCost;
        scanf("%d %d %d", &hireCost, &salary, &fireCost);

        vector<int> need(n);
        int maxNeed = 0;
        for (int i = 0; i < n; ++i) {
            scanf("%d", &need[i]);
            if (need[i] > maxNeed) maxNeed = need[i];
        }

        const long long INF = (long long)1e18;
        int M = maxNeed;  // Keeping more than maxNeed workers is never useful

        // prev[j] = min cost for handled months with j workers on hand at month end
        vector<long long> prev(M + 1, INF), cur(M + 1, INF);
        prev[0] = 0;  // No workers before the first month

        for (int i = 0; i < n; ++i) {
            fill(cur.begin(), cur.end(), INF);

            // suffix[k] = min over k2 >= k of prev[k2] + k2 * fireCost
            vector<long long> suffix(M + 2, INF);
            for (int k = M; k >= 0; --k) {
                long long v = prev[k];
                if (v < INF) v += (long long)k * fireCost;
                suffix[k] = min(suffix[k + 1], v);
            }

            // prefMin = min over k <= j of prev[k] - k * hireCost
            long long prefMin = INF;
            for (int j = 0; j <= M; ++j) {
                long long v = prev[j];
                if (v < INF) v -= (long long)j * hireCost;
                prefMin = min(prefMin, v);

                if (j < need[i]) continue;  // Month i needs at least need[i] workers

                long long best = INF;
                // Case 1: workers increased (hire j - k workers)
                if (prefMin < INF) best = min(best, prefMin + (long long)j * hireCost);
                // Case 2: workers decreased (fire k - j workers)
                if (suffix[j + 1] < INF) best = min(best, suffix[j + 1] - (long long)j * fireCost);
                if (best < INF) cur[j] = best + (long long)j * salary;
            }
            prev.swap(cur);
        }

        // Terminating workers at the end of the last month costs nothing
        long long ans = INF;
        for (int j = 0; j <= M; ++j) ans = min(ans, prev[j]);

        ++caseNo;
        printf("Case %d, cost = $%lld\n", caseNo, ans);
    }
    return 0;
}
