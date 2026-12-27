#include <bits/stdc++.h>
using namespace std;

struct Point {
    long double x, y;
    Point() : x(0), y(0) {}
    Point(long double x_, long double y_) : x(x_), y(y_) {}
};

Point operator-(const Point& a, const Point& b) {
    return Point(a.x - b.x, a.y - b.y);
}

Point operator+(const Point& a, const Point& b) {
    return Point(a.x + b.x, a.y + b.y);
}

Point operator*(const Point& a, long double k) {
    return Point(a.x * k, a.y * k);
}

long double cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}

long double cross(const Point& o, const Point& a, const Point& b) {
    return cross(a - o, b - o);
}

const long double EPS = 1e-12L;
const long double INSIDE_EPS = 1e-10L;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<Point> poly(n);
        long double minx = 1e18, maxx = -1e18, miny = 1e18, maxy = -1e18;
        for (int i = 0; i < n; ++i) {
            long double x, y;
            cin >> x >> y;
            poly[i] = Point(x, y);
            minx = min(minx, x);
            maxx = max(maxx, x);
            miny = min(miny, y);
            maxy = max(maxy, y);
        }

        // Initial clip polygon: rectangle slightly larger than bounding box, CCW
        vector<Point> clip;
        clip.push_back(Point(minx - 10, miny - 10));
        clip.push_back(Point(maxx + 10, miny - 10));
        clip.push_back(Point(maxx + 10, maxy + 10));
        clip.push_back(Point(minx - 10, maxy + 10));

        // Clip against each edge of the polygon
        for (int i = 0; i < n; ++i) {
            Point A = poly[i];
            Point B = poly[(i + 1) % n];
            Point dir = B - A;

            vector<Point> newClip;
            int m = (int)clip.size();
            if (m == 0) break;

            for (int j = 0; j < m; ++j) {
                Point P = clip[j];
                Point Q = clip[(j + 1) % m];
                long double cp = cross(dir, P - A);
                long double cq = cross(dir, Q - A);

                bool pin = (cp >= -INSIDE_EPS);
                bool qin = (cq >= -INSIDE_EPS);

                if (pin) {
                    newClip.push_back(P);
                }
                if ((cp > EPS && cq < -EPS) || (cp < -EPS && cq > EPS)) {
                    // Intersection point
                    long double t = cp / (cp - cq);
                    Point inter = P + (Q - P) * t;
                    newClip.push_back(inter);
                }
            }
            clip = newClip;
            if (clip.empty()) break;
        }

        if (!clip.empty()) {
            cout << 1 << "\n";
        } else {
            cout << 0 << "\n";
        }
    }

    return 0;
}
