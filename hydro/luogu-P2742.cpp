#include <bits/stdc++.h>
using namespace std;

// A point with coordinates scaled by 100, so all comparisons are exact.
struct Point {
    long long x, y;
};

static bool cmpPoint(const Point &a, const Point &b) {
    if (a.x != b.x) return a.x < b.x;
    return a.y < b.y;
}

// Twice the signed area of triangle (o, a, b); positive means counter-clockwise.
static long long cross(const Point &o, const Point &a, const Point &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

// Parse a decimal number with at most two fractional digits into an integer
// equal to value * 100, without going through floating point.
static long long parseFixed(const char *s) {
    int i = 0;
    int sign = 1;
    if (s[i] == '+' || s[i] == '-') {
        if (s[i] == '-') sign = -1;
        i++;
    }
    long long intPart = 0;
    while (s[i] >= '0' && s[i] <= '9') {
        intPart = intPart * 10 + (s[i] - '0');
        i++;
    }
    long long frac = 0;
    int digits = 0;
    if (s[i] == '.') {
        i++;
        while (digits < 2 && s[i] >= '0' && s[i] <= '9') {
            frac = frac * 10 + (s[i] - '0');
            digits++;
            i++;
        }
    }
    while (digits < 2) {
        frac *= 10;
        digits++;
    }
    return sign * (intPart * 100 + frac);
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;

    vector<Point> pts;
    pts.reserve(n);
    char buf[64];
    for (int i = 0; i < n; i++) {
        if (scanf("%63s", buf) != 1) return 0;
        long long x = parseFixed(buf);
        if (scanf("%63s", buf) != 1) return 0;
        long long y = parseFixed(buf);
        pts.push_back(Point{x, y});
    }

    sort(pts.begin(), pts.end(), cmpPoint);
    pts.erase(unique(pts.begin(), pts.end(),
                     [](const Point &a, const Point &b) {
                         return a.x == b.x && a.y == b.y;
                     }),
              pts.end());

    int m = (int)pts.size();
    if (m == 1) {
        printf("0.00\n");
        return 0;
    }

    // Andrew's monotone chain; collinear points on the hull edges are dropped,
    // which keeps the perimeter unchanged and the hull minimal.
    vector<Point> hull;
    hull.reserve(2 * m);
    for (int i = 0; i < m; i++) {
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    size_t lowerSize = hull.size() + 1;
    for (int i = m - 2; i >= 0; i--) {
        while (hull.size() >= lowerSize &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], pts[i]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(pts[i]);
    }
    hull.pop_back();

    long double perimeter = 0.0L;
    size_t h = hull.size();
    for (size_t i = 0; i < h; i++) {
        const Point &a = hull[i];
        const Point &b = hull[(i + 1) % h];
        long double dx = (long double)(a.x - b.x);
        long double dy = (long double)(a.y - b.y);
        perimeter += sqrtl(dx * dx + dy * dy);
    }
    perimeter /= 100.0L;

    printf("%.2f\n", (double)perimeter);
    return 0;
}
