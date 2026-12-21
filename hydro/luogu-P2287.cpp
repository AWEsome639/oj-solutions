#include <bits/stdc++.h>
using namespace std;

struct Point {
    long double x, y, z;
    Point() : x(0), y(0), z(0) {}
    Point(long double x_, long double y_, long double z_) : x(x_), y(y_), z(z_) {}

    Point operator+(const Point& o) const { return Point(x + o.x, y + o.y, z + o.z); }
    Point operator-(const Point& o) const { return Point(x - o.x, y - o.y, z - o.z); }
    Point operator*(long double k) const { return Point(x * k, y * k, z * k); }
    Point operator/(long double k) const { return Point(x / k, y / k, z / k); }
    Point operator-() const { return Point(-x, -y, -z); }
};

long double dot(const Point& a, const Point& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Point cross(const Point& a, const Point& b) {
    return Point(a.y * b.z - a.z * b.y,
                 a.z * b.x - a.x * b.z,
                 a.x * b.y - a.y * b.x);
}

long double length(const Point& a) {
    return sqrtl(dot(a, a));
}

struct Plane {
    Point n;
    Point a;
};

struct Point2 {
    long double x, y;
};

long double cross2(const Point2& o, const Point2& a, const Point2& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

long double hullArea(vector<Point2> pts) {
    sort(pts.begin(), pts.end(), [](const Point2& a, const Point2& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });

    vector<Point2> q;
    for (const auto& p : pts) {
        if (q.empty() ||
            fabsl(q.back().x - p.x) > 1e-18L ||
            fabsl(q.back().y - p.y) > 1e-18L) {
            q.push_back(p);
        }
    }

    int m = (int)q.size();
    if (m < 3) return 0.0L;

    vector<Point2> h(2 * m);
    int k = 0;

    for (int i = 0; i < m; ++i) {
        while (k >= 2 && cross2(h[k - 2], h[k - 1], q[i]) <= 1e-18L) --k;
        h[k++] = q[i];
    }

    int lower = k;
    for (int i = m - 2; i >= 0; --i) {
        while (k > lower && cross2(h[k - 2], h[k - 1], q[i]) <= 1e-18L) --k;
        h[k++] = q[i];
    }

    if (k > 1) --k;
    if (k < 3) return 0.0L;

    long double area = 0.0L;
    for (int i = 0; i < k; ++i) {
        int j = (i + 1) % k;
        area += h[i].x * h[j].y - h[i].y * h[j].x;
    }

    return fabsl(area) * 0.5L;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<Point> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].x >> p[i].y >> p[i].z;
    }

    Point center(0, 0, 0);
    for (int i = 0; i < n; ++i) center = center + p[i];
    center = center / (long double)n;

    long double extent = 0.0L;
    for (int i = 0; i < n; ++i) {
        p[i] = p[i] - center;
        extent = max(extent, fabsl(p[i].x));
        extent = max(extent, fabsl(p[i].y));
        extent = max(extent, fabsl(p[i].z));
    }

    if (extent == 0.0L) {
        cout << "0.000000\n";
        return 0;
    }

    const long double EPS = 1e-10L;
    const long double EPS_ON = 1e-8L;
    const long double EPS_PAR = 1e-9L;
    const long double EPS_PLANE = 1e-8L;

    vector<Plane> planes;

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                Point e1 = p[j] - p[i];
                Point e2 = p[k] - p[i];
                Point normal = cross(e1, e2);
                long double len = length(normal);

                if (len <= 1e-18L) continue;
                normal = normal / len;

                long double mn = 1e100L;
                long double mx = -1e100L;

                for (int t = 0; t < n; ++t) {
                    long double v = dot(normal, p[t] - p[i]);
                    mn = min(mn, v);
                    mx = max(mx, v);
                }

                if (mx > EPS && mn < -EPS) continue;

                bool allCoplanar = (mx <= EPS && mn >= -EPS);

                if (!allCoplanar) {
                    if (mx <= EPS) {
                        // normal already points outward
                    } else {
                        normal = -normal;
                    }
                } else {
                    long double ax = fabsl(normal.x);
                    long double ay = fabsl(normal.y);
                    long double az = fabsl(normal.z);

                    bool flip = false;
                    if (ax >= ay && ax >= az) {
                        flip = (normal.x < 0);
                    } else if (ay >= ax && ay >= az) {
                        flip = (normal.y < 0);
                    } else {
                        flip = (normal.z < 0);
                    }

                    if (flip) normal = -normal;
                }

                bool found = false;

                for (const auto& pl : planes) {
                    if (fabsl(dot(normal, pl.n) - 1.0L) <= EPS_PAR &&
                        fabsl(dot(pl.n, p[i] - pl.a)) <= EPS_PLANE) {
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    planes.push_back({normal, p[i]});
                }
            }
        }
    }

    long double answer = 0.0L;

    for (const auto& pl : planes) {
        vector<Point> onPlane;

        for (int i = 0; i < n; ++i) {
            if (fabsl(dot(pl.n, p[i] - pl.a)) <= EPS_ON) {
                onPlane.push_back(p[i]);
            }
        }

        if (onPlane.size() < 3) continue;

        Point origin = onPlane[0];

        long double ax = fabsl(pl.n.x);
        long double ay = fabsl(pl.n.y);
        long double az = fabsl(pl.n.z);

        Point axis;
        if (ax <= ay && ax <= az) {
            axis = Point(1, 0, 0);
        } else if (ay <= ax && ay <= az) {
            axis = Point(0, 1, 0);
        } else {
            axis = Point(0, 0, 1);
        }

        Point u = cross(pl.n, axis);
        u = u / length(u);
        Point v = cross(pl.n, u);

        vector<Point2> pts;

        for (const auto& q : onPlane) {
            Point diff = q - origin;
            pts.push_back({dot(diff, u), dot(diff, v)});
        }

        answer += hullArea(pts);
    }

    if (fabsl(answer) < 0.5e-12L) answer = 0.0L;

    cout.setf(ios::fixed);
    cout << setprecision(6) << (double)(answer + 1e-12L) << "\n";

    return 0;
}
