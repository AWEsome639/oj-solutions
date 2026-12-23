#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const double PI = acos(-1.0);
    double w, h;

    cout << fixed << setprecision(3);

    while (cin >> w >> h) {
        if (w == 0.0 && h == 0.0) break;
        if (w > h) swap(w, h);

        // Case 1: the cylinder height is w.
        // The circle uses height 2r, and the remaining height is rolled
        // around the circumference, so 2*PI*r <= h - 2r.
        double r1 = min(w / 2.0, h / (2.0 * (PI + 1.0)));
        double v1 = PI * r1 * r1 * w;

        // Case 2: the remaining height becomes the cylinder height.
        // The width is rolled around the circumference, so 2*PI*r <= w.
        double r2 = min(h / 3.0, w / (2.0 * PI));
        double v2 = PI * r2 * r2 * (h - 2.0 * r2);

        double ans = max(v1, v2);
        if (fabs(ans) < 0.0005) ans = 0.0;

        cout << ans << '\n';
    }

    return 0;
}
