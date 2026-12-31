#include <bits/stdc++.h>
using namespace std;
// ABC474 E: min cost to buy all products; every no-coupon buy yields one coupon
// cost(k) = sumB + (sum of k smallest (A-B)) + max(0, N-2k) * minA
int main() {
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int N; scanf("%d", &N);
        vector<long long> d(N);
        long long sumB = 0, minA = LLONG_MAX;
        for (int i = 0; i < N; i++) {
            long long a, b; scanf("%lld %lld", &a, &b);
            d[i] = a - b; sumB += b; minA = min(minA, a);
        }
        sort(d.begin(), d.end());
        long long pref = 0, best = LLONG_MAX;
        for (int k = 0; k <= N; k++) {
            if (k > 0) pref += d[k - 1];
            long long extra = (N - 2LL * k > 0) ? (N - 2LL * k) * minA : 0;
            best = min(best, pref + extra);
        }
        printf("%lld\n", sumB + best);
    }
    return 0;
}
