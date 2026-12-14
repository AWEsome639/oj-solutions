#include <bits/stdc++.h>
using namespace std;

const double PI = acos(-1.0);

struct Pt { double x, y; };

double brightness(double alpha, double r) {
    double s = r / 100.0;
    double h = floor(alpha / 60.0);
    double f = alpha / 60.0 - h;
    double p = 1.0 - s;
    double q = 1.0 - f * s;
    double t = 1.0 - (1.0 - f) * s;
    double R, G, B;
    if (h < 1)      { R = 1; G = t; B = p; }
    else if (h < 2) { R = q; G = 1; B = p; }
    else if (h < 3) { R = p; G = 1; B = t; }
    else if (h < 4) { R = p; G = q; B = 1; }
    else if (h < 5) { R = t; G = p; B = 1; }
    else            { R = 1; G = p; B = q; }
    return 0.30 * R + 0.59 * G + 0.11 * B;
}

double alphaOf(Pt p) {
    double a = -atan2(p.y, p.x) * 180.0 / PI;
    a = fmod(a, 360.0);
    if (a < 0) a += 360.0;
    return a;
}

double brightAt(Pt p1, Pt p2, double t) {
    Pt p = { p1.x + (p2.x - p1.x) * t, p1.y + (p2.y - p1.y) * t };
    double r = sqrt(p.x * p.x + p.y * p.y) * 100.0;
    return brightness(alphaOf(p), r);
}

int main() {
    int T;
    cin >> T;
    cout << fixed << setprecision(4);
    while (T--) {
        double a1, r1, a2, r2;
        cin >> a1 >> r1 >> a2 >> r2;
        double r1c = r1 / 100.0, r2c = r2 / 100.0;
        Pt p1 = { r1c * cos(a1 * PI / 180.0), -r1c * sin(a1 * PI / 180.0) };
        Pt p2 = { r2c * cos(a2 * PI / 180.0), -r2c * sin(a2 * PI / 180.0) };
        vector<double> ts = { 0.0, 1.0 };
        for (int k = 0; k < 6; k++) {
            double th = k * 60.0 * PI / 180.0;
            double b = sin(th) * p1.x - cos(th) * p1.y;
            double a = sin(th) * (p2.x - p1.x) - cos(th) * (p2.y - p1.y);
            if (fabs(a) < 1e-12) continue;
            double t = -b / a;
            if (t >= -1e-9 && t <= 1.0 + 1e-9) {
                t = max(0.0, min(1.0, t));
                ts.push_back(t);
            }
        }
        double best = 0.0;
        for (double t : ts) best = max(best, brightAt(p1, p2, t));
        cout << best << "\n";
    }
    return 0;
}
// Time: O(T), Memory: O(1)
