#include <bits/stdc++.h>
using namespace std;

int main() {
    int k;
    scanf("%d", &k);
    vector<pair<long long, int>> all;
    for (int c = 1; c <= k; c++) {
        int n;
        scanf("%d", &n);
        for (int i = 0; i < n; i++) {
            long long x;
            scanf("%lld", &x);
            all.push_back({x, c});
        }
    }
    sort(all.begin(), all.end());
    vector<long long> best(k + 1, -1);
    int m = all.size();
    for (int i = 0; i < m; i++) {
        long long L = all[i].first;
        int c = all[i].second;
        // pick two largest maxima among colors != c, distinct colors
        long long x1 = -1, x2 = -1;
        int c1 = -1, c2 = -1;
        for (int col = 1; col <= k; col++) {
            if (col == c || best[col] < 0) continue;
            if (best[col] > x1) {
                x2 = x1; c2 = c1;
                x1 = best[col]; c1 = col;
            } else if (best[col] > x2) {
                x2 = best[col]; c2 = col;
            }
        }
        if (x2 >= 0 && x1 + x2 > L) {
            printf("%d %lld %d %lld %d %lld\n", c1, x1, c2, x2, c, L);
            return 0;
        }
        if (L > best[c]) best[c] = L;
    }
    printf("NIE\n");
    return 0;
}
// Time: O(total log total + k * total), Memory: O(total + k)
