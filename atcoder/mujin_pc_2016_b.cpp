#include <cstdio>
#include <cmath>
#include <algorithm>

int main() {
    double a, b, c;
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) return 0;
    double outer = a + b + c;
    double inner = std::max(0.0, std::max(std::fabs(a - b) - c, c - (a + b)));
    double pi = std::acos(-1.0);
    double area = pi * (outer * outer - inner * inner);
    printf("%.10f\n", area);
    return 0;
}
