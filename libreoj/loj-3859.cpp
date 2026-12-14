#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<array<long long, 3>> cnt(n);
    vector<long long> best(n);
    vector<bool> covered(3, false);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld", &cnt[i][0], &cnt[i][1], &cnt[i][2]);
        total += cnt[i][0] + cnt[i][1] + cnt[i][2];
        int t = 0;
        for (int k = 1; k < 3; k++) if (cnt[i][k] > cnt[i][t]) t = k;
        best[i] = cnt[i][t];
        covered[t] = true;
    }
    long long kept = 0;
    for (int i = 0; i < n; i++) kept += best[i];

    vector<int> missing;
    for (int t = 0; t < 3; t++) if (!covered[t]) missing.push_back(t);

    if (!missing.empty()) {
        vector<vector<long long>> loss(n, vector<long long>(3));
        for (int i = 0; i < n; i++)
            for (int t = 0; t < 3; t++)
                loss[i][t] = best[i] - cnt[i][t];

        long long bestLoss = LLONG_MAX;
        if (missing.size() == 1) {
            int t = missing[0];
            for (int i = 0; i < n; i++) bestLoss = min(bestLoss, loss[i][t]);
        } else {
            int t1 = missing[0], t2 = missing[1];
            // two smallest shelves for t2, with indices
            long long m1 = LLONG_MAX, m2 = LLONG_MAX;
            int i1 = -1;
            for (int i = 0; i < n; i++) {
                if (loss[i][t2] < m1) { m2 = m1; m1 = loss[i][t2]; i1 = i; }
                else if (loss[i][t2] < m2) m2 = loss[i][t2];
            }
            for (int i = 0; i < n; i++) {
                long long second = (i != i1) ? m1 : m2;
                bestLoss = min(bestLoss, loss[i][t1] + second);
            }
        }
        kept -= bestLoss;
    }
    printf("%lld\n", total - kept);
    return 0;
}
// Time: O(n), Memory: O(n)
