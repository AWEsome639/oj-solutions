// LOJ 2022 「AHOI/HNOI2017」队长快跑
// 可见性图 + Dijkstra：路径只能是 x 单调的折线，拐点必在火焰源点，
// 枚举所有点对（x 严格增大），用射线-线段相交判定是否可见（射线源点可通过）。
// 复杂度 O(n^3)，仅能覆盖 n <= 300 的小数据；完整解需要扫描线优化。
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

struct P { double x, y; };
struct Ray { P s; double dx, dy; };

int n;
double PX, PY;
vector<Ray> rays;
vector<P> pts;      // 0: 起点, 1: 终点, 2..: 机关

static inline double cross(double ax, double ay, double bx, double by) {
    return ax * by - ay * bx;
}
static inline double dot(double ax, double ay, double bx, double by) {
    return ax * bx + ay * by;
}

// 线段 A->B 是否被某条射线挡住（射线源点可通过；射线 t>0 的部分不可通过）
bool blocked(P A, P B) {
    double wx = B.x - A.x, wy = B.y - A.y;
    double wl = sqrt(wx * wx + wy * wy);
    if (wl < 1e-15) return true;
    for (size_t k = 0; k < rays.size(); k++) {
        double dx = rays[k].dx, dy = rays[k].dy;
        double D = cross(wx, wy, dx, dy);
        double sxp = rays[k].s.x - A.x, syp = rays[k].s.y - A.y;
        if (fabs(D) <= 1e-12) {
            // 平行：若共线，检查线段是否有长度部分落在射线 t>0 上
            if (fabs(cross(sxp, syp, wx, wy)) > 1e-9) continue;
            double tA = dot(A.x - rays[k].s.x, A.y - rays[k].s.y, dx, dy);
            double tB = dot(B.x - rays[k].s.x, B.y - rays[k].s.y, dx, dy);
            double tmax = max(tA, tB);
            if (tmax > 1e-9) return true;
            continue;
        }
        double u = cross(sxp, syp, dx, dy) / D;
        double t = cross(sxp, syp, wx, wy) / D;
        if (u > 1e-9 && u < 1.0 - 1e-9 && t > 1e-9) return true;
    }
    return false;
}

int main() {
    if (scanf("%d %lf %lf", &n, &PX, &PY) != 3) return 0;
    rays.resize(n);
    for (int i = 0; i < n; i++) {
        double x, y, th;
        scanf("%lf %lf %lf", &x, &y, &th);
        rays[i].s.x = x; rays[i].s.y = y;
        rays[i].dx = cos(th); rays[i].dy = sin(th);
    }
    int V = n + 2;
    pts.resize(V);
    pts[0].x = 0; pts[0].y = 0;
    pts[1].x = PX; pts[1].y = PY;
    for (int i = 0; i < n; i++) { pts[2 + i].x = rays[i].s.x; pts[2 + i].y = rays[i].s.y; }

    const double INF = 1e100;
    vector<double> dist(V, INF);
    vector<char> done(V, 0);
    dist[0] = 0;
    for (int it = 0; it < V; it++) {
        int u = -1;
        double best = INF;
        for (int i = 0; i < V; i++)
            if (!done[i] && dist[i] < best) { best = dist[i]; u = i; }
        if (u < 0) break;
        done[u] = 1;
        for (int v = 0; v < V; v++) {
            if (done[v] || v == u) continue;
            if (pts[v].x - pts[u].x <= 1e-12) continue;   // 必须 x 严格前进
            double w = hypot(pts[v].x - pts[u].x, pts[v].y - pts[u].y);
            // 剪枝：即使可见也松弛不了，就不做可见性判定
            if (dist[u] + w >= dist[v]) continue;
            if (blocked(pts[u], pts[v])) continue;
            dist[v] = dist[u] + w;
        }
    }
    if (dist[1] >= INF / 2) {
        // 兜底：理论上数据保证有解
        printf("%.10f\n", hypot(PX, PY));
    } else {
        printf("%.10f\n", dist[1]);
    }
    return 0;
}
