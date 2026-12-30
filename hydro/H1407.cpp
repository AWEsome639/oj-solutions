#include <cstdio>
#include <cmath>

static double ax, ay, bx, by, cx, cy, dx, dy, P, Q, R;

static double dist(double x1, double y1, double x2, double y2) {
    double dx2 = x1 - x2, dy2 = y1 - y2;
    return sqrt(dx2 * dx2 + dy2 * dy2);
}

// 给定传送带 AB 上的参数 t，求最优的 CD 上参数 u
static double evalU(double t, double u) {
    double ex = ax + (bx - ax) * t, ey = ay + (by - ay) * t;
    double fx = cx + (dx - cx) * u, fy = cy + (dy - cy) * u;
    return dist(ax, ay, ex, ey) / P + dist(ex, ey, fx, fy) / R + dist(fx, fy, dx, dy) / Q;
}

static double bestU(double t) {
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 200; it++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (evalU(t, m1) < evalU(t, m2)) hi = m2;
        else lo = m1;
    }
    return evalU(t, (lo + hi) / 2.0);
}

int main() {
    if (scanf("%lf %lf %lf %lf", &ax, &ay, &bx, &by) != 4) return 0;
    scanf("%lf %lf %lf %lf", &cx, &cy, &dx, &dy);
    scanf("%lf %lf %lf", &P, &Q, &R);

    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 200; it++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (bestU(m1) < bestU(m2)) hi = m2;
        else lo = m1;
    }
    double t = (lo + hi) / 2.0;
    double res = bestU(t);
    printf("%.2f\n", res);
    return 0;
}
