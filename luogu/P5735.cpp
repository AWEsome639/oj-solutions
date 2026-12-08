// P5735 【深基7.例1】距离函数
// 三点坐标求三角形周长，保留两位小数
#include <cstdio>
#include <cmath>

double dist(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1, dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    double x[3], y[3];
    for (int i = 0; i < 3; ++i) {
        if (scanf("%lf%lf", &x[i], &y[i]) != 2) return 0;
    }
    double p = dist(x[0], y[0], x[1], y[1])
             + dist(x[1], y[1], x[2], y[2])
             + dist(x[0], y[0], x[2], y[2]);
    printf("%.2f\n", p);
    return 0;
}
