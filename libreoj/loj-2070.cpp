// LOJ 2070 「SDOI2016」平凡的骰子
// 每面着地概率 = 该面相对重心张开的立体角 / 4pi
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

struct V3 {
    double x, y, z;
    V3() {}
    V3(double a, double b, double c) : x(a), y(b), z(c) {}
    V3 operator+(const V3 &o) const { return V3(x + o.x, y + o.y, z + o.z); }
    V3 operator-(const V3 &o) const { return V3(x - o.x, y - o.y, z - o.z); }
    V3 operator*(double t) const { return V3(x * t, y * t, z * t); }
};
static double dot(const V3 &a, const V3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V3 cross(const V3 &a, const V3 &b) {
    return V3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
static double len(const V3 &a) { return sqrt(dot(a, a)); }

int main() {
    int n, f;
    if (scanf("%d %d", &n, &f) != 2) return 0;
    vector<V3> p(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lf %lf %lf", &p[i].x, &p[i].y, &p[i].z);
    vector<vector<int> > face(f);
    for (int i = 0; i < f; i++) {
        int d;
        scanf("%d", &d);
        face[i].resize(d);
        for (int j = 0; j < d; j++) scanf("%d", &face[i][j]);
    }
    // 体积重心：对每个面用扇形三角剖分，从原点做带符号四面体分解
    V3 mom(0, 0, 0);
    double vol = 0;
    for (int i = 0; i < f; i++) {
        const vector<int> &F = face[i];
        for (size_t j = 1; j + 1 < F.size(); j++) {
            const V3 &a = p[F[0]], &b = p[F[j]], &c = p[F[j + 1]];
            double v = dot(a, cross(b, c)) / 6.0;
            vol += v;
            mom = mom + (a + b + c) * (v / 4.0);
        }
    }
    V3 O = mom * (1.0 / vol);
    // 每个面相对 O 的立体角
    for (int i = 0; i < f; i++) {
        const vector<int> &F = face[i];
        int d = (int)F.size();
        vector<V3> q(d);
        for (int j = 0; j < d; j++) q[j] = p[F[j]] - O;
        double omega = 0;
        for (int j = 1; j + 1 < d; j++) {
            const V3 &a = q[0], &b = q[j], &c = q[j + 1];
            double num = dot(a, cross(b, c));
            double den = len(a) * len(b) * len(c) + dot(a, b) * len(c) + dot(b, c) * len(a) +
                         dot(c, a) * len(b);
            omega += 2.0 * atan2(num, den);
        }
        double pr = fabs(omega) / (4.0 * acos(-1.0));
        if (pr < 1e-12) pr = 0;
        if (pr > 1 - 1e-12) pr = 1;
        printf("%.7f\n", pr);
    }
    return 0;
}
