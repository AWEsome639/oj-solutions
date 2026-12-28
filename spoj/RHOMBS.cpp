#include <bits/stdc++.h>
using namespace std;
struct Coord {
    long long a, b; // a + b*sqrt(3)
    Coord& operator+=(const Coord& o) { a += o.a; b += o.b; return *this; }
};
Coord operator-(const Coord& x, const Coord& y) { return {x.a - y.a, x.b - y.b}; }
Coord operator*(const Coord& x, const Coord& y) {
    return {x.a * y.a + 3 * x.b * y.b, x.a * y.b + y.a * x.b};
}
struct Point { Coord x, y; Point& operator+=(const Point& o) { x += o.x; y += o.y; return *this; } };
static const Point DIR[6] = {
    {{-1, 0}, {0, 1}},
    {{ 1, 0}, {0, 1}},
    {{ 2, 0}, {0, 0}},
    {{ 1, 0}, {0, -1}},
    {{-1, 0}, {0, -1}},
    {{-2, 0}, {0, 0}}
};
Point operator*(long long k, const Point& p) {
    return {{k * p.x.a, k * p.x.b}, {k * p.y.a, k * p.y.b}};
}
Coord twice_area(const vector<Point>& v) {
    Coord res{0, 0};
    int m = (int)v.size();
    for (int i = 0; i < m; ++i) {
        int j = (i + 1) % m;
        res += v[j].x * v[i].y - v[i].x * v[j].y;
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        cin >> n;
        Point pos[3] = {};
        vector<Point> v0 = {pos[0]}, v1 = {pos[1]}, v2 = {pos[2]};
        for (int i = 0; i < n; ++i) {
            int d, k;
            cin >> d >> k;
            if (k == 0) continue;
            --d;
            Point vec = (long long)k * DIR[d];
            if (d != 0 && d != 3) { pos[0] += vec; v0.push_back(pos[0]); }
            if (d != 1 && d != 4) { pos[1] += vec; v1.push_back(pos[1]); }
            if (d != 2 && d != 5) { pos[2] += vec; v2.push_back(pos[2]); }
        }
        Coord a0 = twice_area(v0);
        Coord a1 = twice_area(v1);
        Coord a2 = twice_area(v2);
        cout << a0.b / 4 << ' ' << a2.b / 4 << ' ' << a1.b / 4 << '\n';
    }
    return 0;
}
