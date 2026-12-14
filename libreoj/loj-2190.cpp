#include <bits/stdc++.h>
using namespace std;

struct Point {
    double x, y;
};

double dist2(const Point &a, const Point &b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

struct Circle {
    Point c;
    double r2;
};

Circle circle1(const Point &p) {
    return {p, 0.0};
}

Circle circle2(const Point &a, const Point &b) {
    Point c{(a.x + b.x) / 2.0, (a.y + b.y) / 2.0};
    return {c, dist2(a, c)};
}

Circle circle3(const Point &a, const Point &b, const Point &c) {
    double bx = b.x - a.x, by = b.y - a.y;
    double cx = c.x - a.x, cy = c.y - a.y;
    double d = 2.0 * (bx * cy - by * cx);
    double ux = (cy * (bx * bx + by * by) - by * (cx * cx + cy * cy)) / d;
    double uy = (bx * (cx * cx + cy * cy) - cx * (bx * bx + by * by)) / d;
    Point center{a.x + ux, a.y + uy};
    return {center, dist2(a, center)};
}

bool inside(const Circle &c, const Point &p) {
    return dist2(c.c, p) <= c.r2 + 1e-9;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> pts(n);
    for (int i = 0; i < n; ++i) cin >> pts[i].x >> pts[i].y;

    int a, p;
    cin >> a >> p;
    double rad = a * acos(-1.0) / 180.0;
    double cs = cos(rad), sn = sin(rad);
    for (auto &q : pts) {
        double u = q.x * cs + q.y * sn;
        double v = -q.x * sn + q.y * cs;
        q.x = u / p;
        q.y = v;
    }

    mt19937 rng(123456789);
    shuffle(pts.begin(), pts.end(), rng);

    Circle c{pts[0], 0.0};
    for (int i = 0; i < n; ++i) {
        if (inside(c, pts[i])) continue;
        c = circle1(pts[i]);
        for (int j = 0; j < i; ++j) {
            if (inside(c, pts[j])) continue;
            c = circle2(pts[i], pts[j]);
            for (int k = 0; k < j; ++k) {
                if (inside(c, pts[k])) continue;
                c = circle3(pts[i], pts[j], pts[k]);
            }
        }
    }

    cout << fixed << setprecision(3) << sqrt(c.r2) << '\n';
    return 0;
}
// Time: O(n), Memory: O(n)
