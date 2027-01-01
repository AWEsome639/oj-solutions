#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    for (int tc = 1; tc <= T; ++tc) {
        long long n;
        scanf("%lld", &n);
        long long s = (long long)sqrtl((long double)n);
        while ((s + 1) * (s + 1) <= n) ++s;
        while (s * s > n) --s;
        long long ans = LLONG_MAX;
        long long lo = max(0LL, s - 3);
        long long hi = min(n, s + 3);
        for (long long d = lo; d <= hi; ++d) {
            if ((d & 1LL) != (n & 1LL)) continue;
            long long cand = llabs(d * d - n) / 2;
            if (cand < ans) ans = cand;
        }
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
