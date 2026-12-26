#include <bits/stdc++.h>
using namespace std;

int main() {
    int k;
    if (scanf("%d", &k) != 1) return 0;
    while (k--) {
        int n;
        scanf("%d", &n);
        vector<long long> b(n), h(n);
        vector<long double> area(n);
        long double total = 0;
        long double lo = 1e18L, hi = -1e18L;
        for (int i = 0; i < n; i++) {
            long long w, d;
            scanf("%lld %lld %lld %lld", &b[i], &h[i], &w, &d);
            area[i] = (long double)w * (long double)d;
            total += area[i] * (long double)h[i];
            if ((long double)b[i] < lo) lo = (long double)b[i];
            if ((long double)(b[i] + h[i]) > hi) hi = (long double)(b[i] + h[i]);
        }
        long long V;
        scanf("%lld", &V);
        if ((long double)V > total + 1e-12L) {
            printf("OVERFLOW\n");
            continue;
        }
        long double l = lo, r = hi;
        for (int it = 0; it < 100; it++) {
            long double mid = (l + r) / 2;
            long double vol = 0;
            for (int i = 0; i < n; i++) {
                if (mid <= (long double)b[i]) continue;
                long double hh = mid - (long double)b[i];
                if (hh > (long double)h[i]) hh = (long double)h[i];
                vol += area[i] * hh;
            }
            if (vol < (long double)V) l = mid;
            else r = mid;
        }
        printf("%.2Lf\n", (l + r) / 2);
    }
    return 0;
}
