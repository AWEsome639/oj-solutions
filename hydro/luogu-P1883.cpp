#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        int n;
        scanf("%d", &n);

        vector<double> a(n), b(n), c(n);
        for (int i = 0; i < n; ++i) {
            scanf("%lf%lf%lf", &a[i], &b[i], &c[i]);
        }

        double lo = 0.0, hi = 1000.0;

        // Ternary search on the convex function F(x) = max(f_i(x)).
        for (int step = 0; step < 100; ++step) {
            double m1 = lo + (hi - lo) / 3.0;
            double m2 = hi - (hi - lo) / 3.0;

            double v1 = -1e100, v2 = -1e100;
            for (int i = 0; i < n; ++i) {
                double f1 = a[i] * m1 * m1 + b[i] * m1 + c[i];
                double f2 = a[i] * m2 * m2 + b[i] * m2 + c[i];
                if (f1 > v1) v1 = f1;
                if (f2 > v2) v2 = f2;
            }

            if (v1 < v2) {
                hi = m2;
            } else {
                lo = m1;
            }
        }

        double x = (lo + hi) / 2.0;
        double ans = -1e100;

        for (int i = 0; i < n; ++i) {
            double value = a[i] * x * x + b[i] * x + c[i];
            if (value > ans) ans = value;
        }

        // Avoid printing "-0.0000" due to floating point error.
        if (fabs(ans) < 5e-9) ans = 0.0;

        printf("%.4f\n", ans);
    }

    return 0;
}
