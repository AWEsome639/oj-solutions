#include <bits/stdc++.h>
// INOROUT - Point in convex polygon
// Author: ChatGPT

using namespace std;

// Point structure
struct Point {
    long long x, y;
    Point() : x(0), y(0) {}
    Point(long long x_, long long y_) : x(x_), y(y_) {}
    Point operator-(const Point& b) const {
        return Point(x - b.x, y - b.y);
    }
};

// Cross product of two vectors a and b
long long cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}

int main() {
    int N, Q;
    scanf("%d %d", &N, &Q);
    vector<Point> poly(N);
    for (int i = 0; i < N; ++i) {
        long long x, y;
        scanf("%lld %lld", &x, &y);
        poly[i] = Point(x, y);
    }
    for (int q = 0; q < Q; ++q) {
        long long px, py;
        scanf("%lld %lld", &px, &py);
        Point P(px, py);
        bool inside = true;
        for (int i = 0; i < N; ++i) {
            Point a = poly[i];
            Point b = poly[(i + 1) % N];
            Point ab = b - a;
            Point ap = P - a;
            if (cross(ab, ap) < 0) {
                inside = false;
                break;
            }
        }
        putchar(inside ? 'D' : 'F');
        putchar('\n');
    }
    return 0;
}
