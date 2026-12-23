#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    const double g = 10.0;                 /* gravity */
    const double PI = acos(-1.0);

    while (t--) {
        int V0, K1, K2;
        scanf("%d %d %d", &V0, &K1, &K2);

        /* Score(theta) = (V0^2/g) * ( K1*sin(2t) + (K2/2)*sin(t)^2 )
           derivative: 2*K1*cos(2t) + (K2/2)*sin(2t) = 0
           => tan(2t) = -4*K1/K2  => 2t = atan2(4*K1, -K2) in (0, PI]
           This single formula also covers K2==0 (45 deg) and K1==0 (90 deg). */
        double theta = 0.5 * atan2(4.0 * (double)K1, -(double)K2);

        double s2 = sin(2.0 * theta);
        double s1 = sin(theta);

        double score = (double)V0 * (double)V0 / g *
                       ((double)K1 * s2 + (double)K2 * 0.5 * s1 * s1);

        /* avoid printing "-0.000" style artifacts */
        if (fabs(theta) < 5e-4) theta = 0.0;
        if (fabs(score) < 5e-4) score = 0.0;

        printf("%.3f %.3f\n", theta, score);
    }
    return 0;
}
