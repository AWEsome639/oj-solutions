#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double a, b, d;
    if (!(cin >> a >> b >> d)) return 0;
    const double PI = acos(-1.0);
    double r = d * PI / 180.0;
    double c = cos(r), s = sin(r);
    double x = a * c - b * s;
    double y = a * s + b * c;
    printf("%.20f %.20f\n", x, y);
    return 0;
}
