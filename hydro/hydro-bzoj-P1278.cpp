// BZOJ 1278 / Hydro bzoj-P1278 : vector subset with max squared norm
// Idea: answer = max over unit u of |sum_{i: v_i.u > 0} v_i|.
//   For any subset S: |sum S| = max_u (sum S).u <= max_u sum_i max(0, v_i.u)
//                                    = max_u F(u) <= max_u |sum of open half-plane|
//   so the max over open half-plane subsets equals the true answer.
//   As u rotates, the set only changes when u is perpendicular to some v_i,
//   hence it suffices to test, for every vector i, the two windows
//   (theta_i, theta_i+pi] and (theta_i+pi, theta_i+2pi] in angle order.
#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

static const int MAXN = 100000 + 5;
static const double PI = acos(-1.0);
static const double EPS = 1e-12;

struct Vec {
    double x, y, a;
};

static Vec v[MAXN];
static double ta[2 * MAXN];
static long double px[2 * MAXN + 2], py[2 * MAXN + 2];

static bool cmpAng(const Vec &p, const Vec &q) { return p.a < q.a; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("0.000\n"); return 0; }
    for (int i = 0; i < n; i++) {
        if (scanf("%lf %lf", &v[i].x, &v[i].y) != 2) return 0;
        v[i].a = atan2(v[i].y, v[i].x);
    }
    sort(v, v + n, cmpAng);

    int m = 2 * n;
    for (int i = 0; i < n; i++) {
        ta[i] = v[i].a;
        ta[i + n] = v[i].a + 2.0 * PI;
    }
    px[0] = 0.0;
    py[0] = 0.0;
    for (int i = 0; i < m; i++) {
        const Vec &c = v[i % n];
        px[i + 1] = px[i] + (long double)c.x;
        py[i + 1] = py[i] + (long double)c.y;
    }

    long double best = 0.0L;
    int l1 = 0, r1 = -1, l2 = 0, r2 = -1;
    for (int i = 0; i < n; i++) {
        // window A : angles in (ta[i], ta[i] + pi]   (near open, far closed)
        double lo = ta[i] + EPS;
        double hi = ta[i] + PI + EPS;
        if (l1 < i + 1) l1 = i + 1;
        while (l1 < m && ta[l1] <= lo) l1++;
        if (r1 < l1 - 1) r1 = l1 - 1;
        while (r1 + 1 < m && ta[r1 + 1] <= hi) r1++;
        if (r1 >= l1) {
            long double sx = px[r1 + 1] - px[l1];
            long double sy = py[r1 + 1] - py[l1];
            long double cand = sx * sx + sy * sy;
            if (cand > best) best = cand;
        }
        // window B : angles in (ta[i] + pi, ta[i] + 2pi]
        double lo2 = ta[i] + PI + EPS;
        double hi2 = ta[i] + 2.0 * PI + EPS;
        if (l2 < l1) l2 = l1;
        while (l2 < m && ta[l2] <= lo2) l2++;
        if (r2 < l2 - 1) r2 = l2 - 1;
        while (r2 + 1 < m && ta[r2 + 1] <= hi2) r2++;
        if (r2 >= l2) {
            long double sx = px[r2 + 1] - px[l2];
            long double sy = py[r2 + 1] - py[l2];
            long double cand = sx * sx + sy * sy;
            if (cand > best) best = cand;
        }
    }
    printf("%.3Lf\n", best);
    return 0;
}
