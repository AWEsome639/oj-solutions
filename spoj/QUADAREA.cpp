#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        long double a, b, c, d;
        scanf("%Lf %Lf %Lf %Lf", &a, &b, &c, &d);
        long double s = (a + b + c + d) / 2.0L;
        long double area = sqrtl((s - a) * (s - b) * (s - c) * (s - d));
        printf("%.6Lf\n", area);
    }
    return 0;
}
