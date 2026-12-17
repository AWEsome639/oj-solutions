#include <bits/stdc++.h>
using namespace std;

const double PI = acos(-1.0);

struct Pt { double x, y; };

// Disk coordinate (alpha, r%) -> Cartesian, alpha clockwise
static Pt toCart(int alpha, int r) {
    double ar = alpha * PI / 180.0;
    double rr = r / 100.0;
    Pt p;
    p.x = rr * cos(ar);
    p.y = -rr * sin(ar);
    return p;
}

// Brightness of point (x,y) with V=1, S=r, H=alpha
static double brightness(double x, double y) {
    double s = sqrt(x * x + y * y);
    if (s < 1e-15) return 1.0;
    double a = atan2(-y, x) * 180.0 / PI;
    if (a < 0) a += 360.0;
    if (a >= 360.0) a -= 360.0;
    int h = (int)(a / 60.0);
    if (h > 5) h = 5;
    double f = a / 60.0 - h;
    double p = 1.0 - s;
    double q = 1.0 - f * s;
    double t = 1.0 - (1.0 - f) * s;
    double R, G, B;
    if (h == 0)      { R = 1.0; G = t;   B = p; }
    else if (h == 1) { R = q;   G = 1.0; B = p; }
    else if (h == 2) { R = p;   G = 1.0; B = t; }
    else if (h == 3) { R = p;   G = q;   B = 1.0; }
    else if (h == 4) { R = t;   G = p;   B = 1.0; }
    else             { R = 1.0; G = p;   B = q; }
    return 0.30 * R + 0.59 * G + 0.11 * B;
}

int main() {
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(4);
    while (T--) {
        int a1, r1, a2, r2;
        cin >> a1 >> r1 >> a2 >> r2;
        Pt p1 = toCart(a1, r1);
        Pt p2 = toCart(a2, r2);
        double dx = p2.x - p1.x, dy = p2.y - p1.y;
        double len2 = dx * dx + dy * dy;
        if (len2 < 1e-28) {
            cout << brightness(p1.x, p1.y) << "\n";
            continue;
        }
        // Does the segment pass through origin? Brightness at origin is 1 (global max)
        double cross = p1.x * dy - p1.y * dx;
        double distLine = fabs(cross) / sqrt(len2);
        if (distLine < 1e-12) {
            double t0 = -(p1.x * dx + p1.y * dy) / len2;
            if (t0 >= -1e-12 && t0 <= 1.0 + 1e-12) {
                cout << 1.0000 << "\n";
                continue;
            }
        }
        // Intersections with hue-sector boundary lines through origin (angles 0/60/120)
        vector<double> ts;
        ts.push_back(0.0);
        ts.push_back(1.0);
        for (int k = 0; k < 3; ++k) {
            double th = k * 60.0 * PI / 180.0;
            double sn = sin(th), cs = cos(th);
            double b = sn * p1.x + cs * p1.y;
            double a = sn * dx + cs * dy;
            if (fabs(a) < 1e-15) continue;
            double t = -b / a;
            if (t > 1e-12 && t < 1.0 - 1e-12) ts.push_back(t);
        }
        sort(ts.begin(), ts.end());
        double best = 0.0;
        for (size_t i = 0; i < ts.size(); ++i) {
            double t = ts[i];
            double x = p1.x + dx * t, y = p1.y + dy * t;
            best = max(best, brightness(x, y));
        }
        // Inside each sector brightness is unimodal in polar angle; maximize by ternary search
        for (size_t i = 0; i + 1 < ts.size(); ++i) {
            double lo = ts[i], hi = ts[i + 1];
            if (hi - lo < 1e-15) continue;
            for (int it = 0; it < 120; ++it) {
                double m1 = lo + (hi - lo) / 3.0;
                double m2 = hi - (hi - lo) / 3.0;
                double v1 = brightness(p1.x + dx * m1, p1.y + dy * m1);
                double v2 = brightness(p1.x + dx * m2, p1.y + dy * m2);
                if (v1 < v2) lo = m1; else hi = m2;
            }
            double tm = (lo + hi) * 0.5;
            double vm = brightness(p1.x + dx * tm, p1.y + dy * tm);
            if (vm > best) best = vm;
        }
        if (best < 0.0) best = 0.0;
        if (best > 1.0) best = 1.0;
        // Avoid -0.0000
        if (best < 0.00005 && best > -0.00005) best = 0.0;
        cout << best << "\n";
    }
    return 0;
}
