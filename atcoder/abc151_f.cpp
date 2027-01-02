#include <cstdio>
#include <cmath>
int N;
double px[64], py[64];
bool inside(double cx, double cy, double r) {
    for (int i = 0; i < N; i++) {
        if (hypot(px[i] - cx, py[i] - cy) > r + 1e-9) return false;
    }
    return true;
}
int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; i++) scanf("%lf %lf", &px[i], &py[i]);
    double best = 1e18;
    for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
        double cx = (px[i] + px[j]) / 2.0, cy = (py[i] + py[j]) / 2.0;
        double r = hypot(px[i] - cx, py[i] - cy);
        if (inside(cx, cy, r) && r < best) best = r;
    }
    for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) for (int k = j + 1; k < N; k++) {
        double ax = px[i], ay = py[i], bx = px[j], by = py[j], cx2 = px[k], cy2 = py[k];
        double d = 2.0 * (ax * (by - cy2) + bx * (cy2 - ay) + cx2 * (ay - by));
        if (fabs(d) < 1e-12) continue;
        double a2 = ax * ax + ay * ay, b2 = bx * bx + by * by, c2 = cx2 * cx2 + cy2 * cy2;
        double ux = (a2 * (by - cy2) + b2 * (cy2 - ay) + c2 * (ay - by)) / d;
        double uy = (a2 * (cx2 - bx) + b2 * (ax - cx2) + c2 * (bx - ax)) / d;
        double r = hypot(ax - ux, ay - uy);
        if (inside(ux, uy, r) && r < best) best = r;
    }
    printf("%.15f\n", best);
    return 0;
}
