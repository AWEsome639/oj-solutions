#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    const long double PI = acosl(-1.0L);
    const long double LOG10E = 0.434294481903251827651128918916605082L;
    const long double LOG10_2PI = log10l(2.0L * PI);

    // Exact digit counts for small n.
    const int small[21] = {
        1, 1, 1, 1, 2, 3, 3, 4, 5, 6, 7,
        8, 9, 10, 11, 13, 14, 15, 16, 18, 19
    };

    while (t--) {
        long long n;
        scanf("%lld", &n);

        if (n <= 20) {
            printf("%d\n", small[(int)n]);
            continue;
        }

        long double x = (long double)n;

        // Stirling series for log10(n!).
        long double lg = (x + 0.5L) * log10l(x)
                       - x * LOG10E
                       + 0.5L * LOG10_2PI;

        lg += (1.0L / (12.0L * x)
             - 1.0L / (360.0L * x * x * x)) * LOG10E;

        long long ans = (long long)floorl(lg) + 1;
        printf("%lld\n", ans);
    }

    return 0;
}
