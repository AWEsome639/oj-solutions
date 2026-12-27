#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    cin >> T;
    cout << fixed << setprecision(3);
    for (int k = 1; k <= T; ++k) {
        double x1, y1, x2, y2, R, L;
        cin >> x1 >> y1 >> x2 >> y2 >> R >> L;
        double r = L / sqrt(2.0);
        double dx = x1 - x2, dy = y1 - y2;
        double d = hypot(dx, dy);
        double sum = R + r, diff = fabs(R - r);
        cout << k << ". ";
        // If centers coincide or circles do not intersect at two points
        if (d >= sum || d <= diff || d == 0.0) {
            cout << "No problem" << endl;
        } else {
            double a = (d * d + R * R - r * r) / (2.0 * d);
            double h2 = R * R - a * a;
            double h = (h2 > 0.0) ? sqrt(h2) : 0.0;
            double chord = 2.0 * h;
            cout << chord << endl;
        }
    }
    return 0;
}
