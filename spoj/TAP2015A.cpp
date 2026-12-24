#include <bits/stdc++.h>
using namespace std;
struct Circle { long double x, y, r; };
int main() {
    int N;
    while (scanf("%d", &N) == 1) {
        vector<Circle> c(N);
        for (int i = 0; i < N; ++i) {
            long double x, y, r;
            scanf("%Lf %Lf %Lf", &x, &y, &r);
            c[i] = {x, y, r};
        }
        const long double EPS = 1e-10L;
        auto countAt = [&](long double px, long double py) {
            int cnt = 0;
            for (int k = 0; k < N; ++k) {
                long double dx = px - c[k].x, dy = py - c[k].y;
                long double d2 = dx * dx + dy * dy;
                long double r2 = c[k].r * c[k].r;
                if (d2 <= r2 + 1e-7L) ++cnt;
            }
            return cnt;
        };
        int ans = 0;
        for (int i = 0; i < N; ++i) ans = max(ans, countAt(c[i].x, c[i].y));
        for (int i = 0; i < N; ++i)
            for (int j = i + 1; j < N; ++j) {
                long double dx = c[j].x - c[i].x, dy = c[j].y - c[i].y;
                long double d2 = dx * dx + dy * dy;
                if (d2 < 1e-18L) continue;
                long double d = sqrtl(d2);
                long double r1 = c[i].r, r2 = c[j].r;
                if (d > r1 + r2 + 1e-9L) continue;
                if (d < fabsl(r1 - r2) - 1e-9L) continue;
                long double a = (r1 * r1 - r2 * r2 + d2) / (2.0L * d);
                long double h2 = r1 * r1 - a * a;
                if (h2 < 0) h2 = 0;
                long double h = sqrtl(h2);
                long double ux = dx / d, uy = dy / d;
                long double mx = c[i].x + a * ux, my = c[i].y + a * uy;
                long double px = -uy, py = ux;
                long double x1 = mx + h * px, y1 = my + h * py;
                long double x2 = mx - h * px, y2 = my - h * py;
                ans = max(ans, countAt(x1, y1));
                ans = max(ans, countAt(x2, y2));
            }
        printf("%d\n", ans);
    }
    return 0;
}
