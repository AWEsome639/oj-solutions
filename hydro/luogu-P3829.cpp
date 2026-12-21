#include <bits/stdc++.h>
using namespace std;

const double PI = acos(-1.0);
const double EPS = 1e-9;

struct Point {
    double x, y;
    Point() : x(0), y(0) {}
    Point(double x_, double y_) : x(x_), y(y_) {}
    Point operator+(const Point& o) const { return Point(x + o.x, y + o.y); }
    Point operator-(const Point& o) const { return Point(x - o.x, y - o.y); }
    Point operator*(double k) const { return Point(x * k, y * k); }
    double cross(const Point& o) const { return x * o.y - y * o.x; }
    double dot(const Point& o) const { return x * o.x + y * o.y; }
    double len() const { return sqrt(x * x + y * y); }
};

bool cmp(const Point& a, const Point& b) {
    if (fabs(a.x - b.x) > EPS) return a.x < b.x;
    return a.y < b.y;
}

vector<Point> convexHull(vector<Point> pts) {
    sort(pts.begin(), pts.end(), cmp);
    int n = pts.size();
    vector<Point> hull(2 * n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k >= 2 && (hull[k-1] - hull[k-2]).cross(pts[i] - hull[k-2]) <= EPS) --k;
        hull[k++] = pts[i];
    }
    int lower = k + 1;
    for (int i = n - 2; i >= 0; --i) {
        while (k >= lower && (hull[k-1] - hull[k-2]).cross(pts[i] - hull[k-2]) <= EPS) --k;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1);
    return hull;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    double a, b, r;
    cin >> n;
    cin >> a >> b >> r;

    vector<Point> pts;
    pts.reserve(4 * n);

    double hw = (b / 2.0) - r;
    double hh = (a / 2.0) - r;

    for (int i = 0; i < n; ++i) {
        double x, y, theta;
        cin >> x >> y >> theta;
        double c = cos(theta), s = sin(theta);
        // 4 corners relative to center before rotation
        double dx[4] = {hw, -hw, -hw, hw};
        double dy[4] = {hh, hh, -hh, -hh};
        for (int j = 0; j < 4; ++j) {
            double rx = dx[j] * c - dy[j] * s;
            double ry = dx[j] * s + dy[j] * c;
            pts.push_back(Point(x + rx, y + ry));
        }
    }

    vector<Point> hull = convexHull(pts);
    int m = hull.size();

    double perimeter = 0.0;
    for (int i = 0; i < m; ++i) {
        Point p1 = hull[i];
        Point p2 = hull[(i + 1) % m];
        perimeter += (p2 - p1).len();
    }

    // add the circular arcs contribution
    perimeter += 2.0 * PI * r;

    cout << fixed << setprecision(2) << perimeter << "\n";
    return 0;
}
