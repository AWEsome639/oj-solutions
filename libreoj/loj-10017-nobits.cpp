// LOJ 10017 「一本通 1.2 练习 4」传送带 (SCOI 2010)
// 三分套三分：AB 上的出发参数 t，CD 上的落脚参数 s
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

struct Pt { double x, y; };
static Pt A, B, C, D;
static double P, Q, R;

static inline double len(const Pt &a, const Pt &b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

static inline Pt onAB(double t) {
    return { A.x + (B.x - A.x) * t, A.y + (B.y - A.y) * t };
}
static inline Pt onCD(double s) {
    return { C.x + (D.x - C.x) * s, C.y + (D.y - C.y) * s };
}

static double g(const Pt &X, double s) {
    Pt Y = onCD(s);
    return len(X, Y) / R + len(Y, D) / Q;
}

static double f(double t) {
    Pt X = onAB(t);
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 100; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (g(X, m1) < g(X, m2)) hi = m2; else lo = m1;
    }
    // A 沿 AB 到 X 的时间 + X 直穿平面到 CD + 沿 CD 到 D
    return t * len(A, B) / P + g(X, (lo + hi) * 0.5);
}

int main() {
    if (scanf("%lf %lf %lf %lf", &A.x, &A.y, &B.x, &B.y) != 4) return 0;
    if (scanf("%lf %lf %lf %lf", &C.x, &C.y, &D.x, &D.y) != 4) return 0;
    if (scanf("%lf %lf %lf", &P, &Q, &R) != 3) return 0;

    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < 100; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        if (f(m1) < f(m2)) hi = m2; else lo = m1;
    }
    double ans = f((lo + hi) * 0.5);
    ans = min(ans, f(0.0));
    ans = min(ans, f(1.0));
    printf("%.2f\n", ans);
    return 0;
}
