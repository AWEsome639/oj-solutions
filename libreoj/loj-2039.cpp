// LOJ 2039 「SHOI2015」激光发生器
// 逐次求射线与线段交点，取最近的；按 beta = lambda*alpha 计算偏转方向，最多 10 次。
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

struct Seg {
    double x1, y1, x2, y2, lam;
};

static inline double cross2(double ax, double ay, double bx, double by) {
    return ax * by - ay * bx;
}

int main() {
    double ox, oy, dx, dy;
    if (scanf("%lf %lf %lf %lf", &ox, &oy, &dx, &dy) != 4) return 0;
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Seg> seg(n);
    for (int i = 0; i < n; i++) {
        long long x1, y1, x2, y2, a, b;
        scanf("%lld %lld %lld %lld %lld %lld", &x1, &y1, &x2, &y2, &a, &b);
        seg[i].x1 = (double)x1; seg[i].y1 = (double)y1;
        seg[i].x2 = (double)x2; seg[i].y2 = (double)y2;
        seg[i].lam = (double)a / (double)b;
    }
    double vx = dx, vy = dy;
    double vl = sqrt(vx * vx + vy * vy);
    vx /= vl; vy /= vl;

    vector<int> hits;
    const double EPS = 1e-12;

    for (int step = 0; step < 10; step++) {
        int best = -1;
        double bestT = 0;
        double bx = 0, by = 0;
        for (int i = 0; i < n; i++) {
            double wx = seg[i].x2 - seg[i].x1;
            double wy = seg[i].y2 - seg[i].y1;
            double wl = sqrt(wx * wx + wy * wy);
            if (wl < EPS) continue;
            double den = cross2(vx, vy, wx, wy);
            if (fabs(den) <= 1e-12 * wl) continue;  // 平行：不偏转
            double ax = seg[i].x1 - ox, ay = seg[i].y1 - oy;
            double t = cross2(ax, ay, wx, wy) / den;
            double s = cross2(ax, ay, vx, vy) / den;
            if (t <= 1e-9) continue;                // 只取前方
            if (s < -1e-9 || s > 1.0 + 1e-9) continue;
            if (best == -1 || t < bestT) {
                best = i; bestT = t;
                bx = ox + t * vx; by = oy + t * vy;
            }
        }
        if (best == -1) break;
        hits.push_back(best + 1);
        // 偏转
        const Seg &sg = seg[best];
        double wx = sg.x2 - sg.x1, wy = sg.y2 - sg.y1;
        double wl = sqrt(wx * wx + wy * wy);
        double ux = wx / wl, uy = wy / wl;          // 切向单位向量
        double nx = -uy, ny = ux;                    // 法向单位向量
        double vn = vx * nx + vy * ny;
        double vu = vx * ux + vy * uy;
        double sn = (vn >= 0 ? 1.0 : -1.0);
        double st = (vu >= 0 ? 1.0 : -1.0);
        double ca = fabs(vn);                        // cos(alpha)
        if (ca > 1) ca = 1;
        double alpha = acos(ca);
        if (fabs(vu) < 1e-15) alpha = 0;             // 正对法向
        double beta = sg.lam * alpha;
        double cb = cos(beta), sb = sin(beta);
        double nvx = -sn * cb * nx + st * sb * ux;
        double nvy = -sn * cb * ny + st * sb * uy;
        double nl = sqrt(nvx * nvx + nvy * nvy);
        if (nl < 1e-15) break;
        vx = nvx / nl; vy = nvy / nl;
        ox = bx; oy = by;
    }
    if (hits.empty()) {
        printf("NONE\n");
    } else {
        for (size_t i = 0; i < hits.size(); i++) {
            if (i) printf(" ");
            printf("%d", hits[i]);
        }
        printf("\n");
    }
    return 0;
}
