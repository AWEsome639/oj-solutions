#include <cstdio>

const int NMAX = 300005;

int n;
long long weeks;
long long a[NMAX], b[NMAX];

bool able(long long target) {
    long long used = 0, cap = (long long)n * weeks;
    for (int i = 0; i < n; ++i) {
        long long cnt;
        if (a[i] > b[i]) {
            long long full = a[i] * weeks;
            if (full >= target) {
                cnt = (target + a[i] - 1) / a[i];
            } else {
                long long rest = target - full;
                cnt = weeks + (rest + b[i] - 1) / b[i];
            }
        } else {
            cnt = (target + b[i] - 1) / b[i];
        }
        used += cnt;
        if (used > cap) return false;
    }
    return used <= cap;
}

int main() {
    scanf("%d %lld", &n, &weeks);
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    for (int i = 0; i < n; ++i) scanf("%lld", &b[i]);
    long long lo = 0, hi = 1000000000000000000LL;
    while (lo < hi) {
        long long mid = (lo + hi + 1) / 2;
        if (able(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
