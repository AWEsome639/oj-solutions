#include <bits/stdc++.h>
using namespace std;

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
};

struct Line {
    Point p, v; // p + t*v, v is direction
    Line() {}
    Line(Point a, Point b) : p(a), v(b - a) {}
};

Point lineIntersect(const Line& l1, const Line& l2) {
    double t = (l2.p - l1.p).cross(l2.v) / l1.v.cross(l2.v);
    return l1.p + l1.v * t;
}

// half-plane intersection, counter-clockwise polygon, keep left side of each line
vector<Point> halfPlaneIntersect(vector<Line> lines) {
    // sort by angle
    sort(lines.begin(), lines.end(), [](const Line& a, const Line& b) {
        double angA = atan2(a.v.y, a.v.x);
        double angB = atan2(b.v.y, b.v.x);
        if (fabs(angA - angB) > EPS) return angA < angB;
        return a.v.cross(b.p - a.p) < 0; // keep leftmost
    });
    // remove parallel duplicates
    vector<Line> uniq;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            double angA = atan2(lines[i].v.y, lines[i].v.x);
            double angB = atan2(lines[i-1].v.y, lines[i-1].v.x);
            if (fabs(angA - angB) < EPS) continue;
        }
        uniq.push_back(lines[i]);
    }
    lines = uniq;
    int n = (int)lines.size();
    if (n < 3) return {};
    vector<Point> pts(n);
    vector<Line> q(n);
    int head = 0, tail = 0;
    q[tail++] = lines[0];
    q[tail++] = lines[1];
    for (int i = 2; i < n; ++i) {
        while (head < tail - 1) {
            Point inter = lineIntersect(q[tail-1], q[tail-2]);
            if (lines[i].v.cross(inter - lines[i].p) > -EPS) break;
            tail--;
        }
        while (head < tail - 1) {
            Point inter = lineIntersect(q[head], q[head+1]);
            if (lines[i].v.cross(inter - lines[i].p) > -EPS) break;
            head++;
        }
        q[tail++] = lines[i];
    }
    while (head < tail - 1) {
        Point inter = lineIntersect(q[tail-1], q[tail-2]);
        if (q[head].v.cross(inter - q[head].p) > -EPS) break;
        tail--;
    }
    while (head < tail - 1) {
        Point inter = lineIntersect(q[head], q[head+1]);
        if (q[tail-1].v.cross(inter - q[tail-1].p) > -EPS) break;
        head++;
    }
    if (tail - head < 3) return {};
    vector<Point> result;
    for (int i = head; i < tail; ++i) {
        int j = (i == tail - 1) ? head : i + 1;
        result.push_back(lineIntersect(q[i], q[j]));
    }
    return result;
}

double polygonArea(const vector<Point>& poly) {
    double area = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        area += poly[i].cross(poly[j]);
    }
    return fabs(area) * 0.5;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<Line> allLines;
    for (int i = 0; i < n; ++i) {
        int m;
        cin >> m;
        vector<Point> poly(m);
        for (int j = 0; j < m; ++j) {
            cin >> poly[j].x >> poly[j].y;
        }
        for (int j = 0; j < m; ++j) {
            int k = (j + 1) % m;
            allLines.push_back(Line(poly[j], poly[k]));
        }
    }
    vector<Point> inter = halfPlaneIntersect(allLines);
    double ans = 0;
    if (!inter.empty()) ans = polygonArea(inter);
    cout << fixed << setprecision(3) << ans << "\n";
    return 0;
}
