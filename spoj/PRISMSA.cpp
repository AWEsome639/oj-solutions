#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    const double SQRT3 = sqrt(3.0);
    while (t--) {
        double V;
        scanf("%lf", &V);
        double a = cbrt(4.0 * V);
        double S = (SQRT3 / 2.0) * a * a + 4.0 * SQRT3 * V / a;
        printf("%.10f\n", S);
    }
    return 0;
}
