#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<array<long long, 3>> a(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld %lld", &a[i][0], &a[i][1], &a[i][2]);
    vector<long long> M(8, LLONG_MIN);
    for (int mask = 0; mask < 8; mask++) {
        for (int i = 0; i < n; i++) {
            long long s = 0;
            for (int k = 0; k < 3; k++) if (mask >> k & 1) s += a[i][k];
            M[mask] = max(M[mask], s);
        }
    }
    long long best = LLONG_MAX;
    int idx = -1;
    for (int i = 0; i < n; i++) {
        long long cost = 0;
        for (int mask = 0; mask < 8; mask++) {
            long long s = 0;
            for (int k = 0; k < 3; k++) if (mask >> k & 1) s += a[i][k];
            cost = max(cost, M[mask] - s);
        }
        if (cost < best) { best = cost; idx = i + 1; }
    }
    printf("%lld %d\n", best, idx);
    return 0;
}
// Time: O(n * 8 * 3), Memory: O(n)
