#include <cstdio>
#include <algorithm>
#include <climits>

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long long s, b;
        scanf("%lld %lld", &s, &b);
        long long best = LLONG_MAX;
        long long lim = std::min<long long>(s - 1, 31);
        for (long long w = 0; w <= lim; ++w) {
            long long pw = 1LL << w;
            long long y = (b + pw - 1) / pw;   /* ceil(b / 2^w) */
            best = std::min(best, w + y);
        }
        printf("%lld\n", s - best);
    }
    return 0;
}
