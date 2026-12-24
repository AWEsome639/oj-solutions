#include <bits/stdc++.h>
using namespace std;
static inline long double areaDiff(long double c, long double a, long double b) {
    long double sum = a + b, dif = a - b;
    long double P = (sum * sum - c * c) * (c * c - dif * dif);
    if (P <= 0) return 1e100L;
    long double R2 = a * a * b * b * c * c / P;
    long double r2 = P / (4.0L * (sum + c) * (sum + c));
    return R2 - r2;
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    const long double phi = (sqrtl(5.0L) - 1.0L) / 2.0L;
    while (t--) {
        long double a, b;
        scanf("%Lf %Lf", &a, &b);
        if (a <= 0 || b <= 0) { printf("ambiguous\n"); continue; }
        long double lo = fabsl(a - b), hi = a + b;
        long double x1 = hi - phi * (hi - lo);
        long double x2 = lo + phi * (hi - lo);
        long double f1 = areaDiff(x1, a, b), f2 = areaDiff(x2, a, b);
        for (int it = 0; it < 120; ++it) {
            if (f1 > f2) {
                lo = x1; x1 = x2; f1 = f2;
                x2 = lo + phi * (hi - lo); f2 = areaDiff(x2, a, b);
            } else {
                hi = x2; x2 = x1; f2 = f1;
                x1 = hi - phi * (hi - lo); f1 = areaDiff(x1, a, b);
            }
        }
        long double c = (lo + hi) / 2.0L;
        printf("%.4Lf\n", c);
    }
    return 0;
}
