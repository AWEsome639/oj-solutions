#include <cstdio>
#include <cmath>

int main() {
    int nt;
    if (scanf("%d", &nt) != 1) return 0;
    const double GX = 52.5;
    const double GY = 3.66;
    while (nt-- > 0) {
        double bx, by, gx, gy, r;
        if (scanf("%lf %lf %lf %lf %lf", &bx, &by, &gx, &gy, &r) != 5) break;
        double t1 = atan2(GY - by, GX - bx);
        double t2 = atan2(-GY - by, GX - bx);
        double lo = t1 < t2 ? t1 : t2;
        double hi = t1 < t2 ? t2 : t1;
        double d = hypot(gx - bx, gy - by);
        bool blocked = false;
        if (d <= r) {
            blocked = true;
        } else {
            double alpha = asin(r / d);
            double tg = atan2(gy - by, gx - bx);
            if (tg - alpha <= lo && tg + alpha >= hi) blocked = true;
        }
        printf("%s\n", blocked ? "No goal..." : "Goal!");
    }
    return 0;
}
