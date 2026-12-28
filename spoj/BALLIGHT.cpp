#include <algorithm>
#include <cmath>
#include <cstdio>
#include <utility>
#include <vector>
using namespace std;
static const double PI = acos(-1.0);
static double clamp01(double x) { return max(0.0, min(1.0, x)); }
struct Interval { double a, b; };
static double union_length(vector<Interval> v) {
    if (v.empty()) return 0.0;
    sort(v.begin(), v.end(), [](const Interval& p, const Interval& q) {
        return p.a < q.a;
    });
    double tot = 0.0, a = v[0].a, b = v[0].b;
    for (size_t i = 1; i < v.size(); i++) {
        if (v[i].a <= b) b = max(b, v[i].b);
        else { tot += b - a; a = v[i].a; b = v[i].b; }
    }
    return tot + b - a;
}
static double wall_param(double bx, double by, double th, int wid, double X, double Y) {
    double c = cos(th), s = sin(th);
    if (wid == 0) { double t = -by / s; return (bx + t * c) / X; }
    if (wid == 1) { double t = (X - bx) / c; return (by + t * s) / Y; }
    if (wid == 2) { double t = (Y - by) / s; return (bx + t * c) / X; }
    double t = -bx / c; return (by + t * s) / Y;
}
int main() {
    for (;;) {
        int L, C, X, Y;
        if (scanf("%d %d %d %d", &L, &C, &X, &Y) != 4) break;
        if (L + C + X + Y == 0) break;
        vector<double> lx(L), ly(L), cx(C), cy(C), cr(C);
        for (int i = 0; i < L; i++) scanf("%lf %lf", &lx[i], &ly[i]);
        for (int i = 0; i < C; i++) scanf("%lf %lf %lf", &cx[i], &cy[i], &cr[i]);
        double wx[4] = {0, (double)X, (double)X, 0};
        double wy[4] = {0, 0, (double)Y, (double)Y};
        double result = 0.0;
        for (int wid = 0; wid < 4; wid++) {
            vector<Interval> visibleAll;
            for (int i = 0; i < L; i++) {
                double bx = lx[i], by = ly[i];
                double th1 = atan2(wy[0] - by, wx[0] - bx);
                double th2 = atan2(wy[1] - by, wx[1] - bx);
                // use actual endpoints of this wall
                int p1 = wid, p2 = (wid + 1) % 4;
                th1 = atan2(wy[p1] - by, wx[p1] - bx);
                th2 = atan2(wy[p2] - by, wx[p2] - bx);
                double d = th2 - th1;
                while (d > PI) d -= 2 * PI;
                while (d < -PI) d += 2 * PI;
                double lo = min(th1, th1 + d), hi = max(th1, th1 + d);
                double mid = (lo + hi) / 2.0;
                vector<Interval> blocked;
                for (int j = 0; j < C; j++) {
                    double dist = hypot(cx[j] - bx, cy[j] - by);
                    double thc = atan2(cy[j] - by, cx[j] - bx);
                    thc += round((mid - thc) / (2 * PI)) * (2 * PI);
                    double alpha = asin(min(1.0, cr[j] / dist));
                    double a = max(lo, thc - alpha), b = min(hi, thc + alpha);
                    if (b > a) {
                        double sa = clamp01(wall_param(bx, by, a, wid, X, Y));
                        double sb = clamp01(wall_param(bx, by, b, wid, X, Y));
                        if (sa > sb) swap(sa, sb);
                        blocked.push_back({sa, sb});
                    }
                }
                sort(blocked.begin(), blocked.end(), [](const Interval& p, const Interval& q) {
                    return p.a < q.a;
                });
                vector<Interval> merged;
                for (auto iv : blocked) {
                    if (!merged.empty() && iv.a <= merged.back().b)
                        merged.back().b = max(merged.back().b, iv.b);
                    else merged.push_back(iv);
                }
                double cur = 0.0;
                for (auto iv : merged) {
                    if (iv.a > cur) visibleAll.push_back({cur, iv.a});
                    cur = max(cur, iv.b);
                }
                if (cur < 1.0) visibleAll.push_back({cur, 1.0});
            }
            result += union_length(visibleAll) * (wid % 2 == 0 ? X : Y);
        }
        printf("%.4f\n", result);
    }
    return 0;
}
