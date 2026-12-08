#include <cstdio>

int main() {
    double t;
    int n;
    if (scanf("%lf %d", &t, &n) != 2) return 0;
    printf("%.3f\n%d\n", t / n, n * 2);
    return 0;
}
