#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
};

long long cross(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool onSegment(const Point& a, const Point& b, const Point& p) {
    if (cross(a, b, p) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

bool segIntersect(const Point& p1, const Point& p2, const Point& p3, const Point& p4) {
    long long d1 = cross(p3, p4, p1);
    long long d2 = cross(p3, p4, p2);
    long long d3 = cross(p1, p2, p3);
    long long d4 = cross(p1, p2, p4);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) &&
        ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0)))
        return true;
    if (d1 == 0 && onSegment(p3, p4, p1)) return true;
    if (d2 == 0 && onSegment(p3, p4, p2)) return true;
    if (d3 == 0 && onSegment(p1, p2, p3)) return true;
    if (d4 == 0 && onSegment(p1, p2, p4)) return true;
    return false;
}

bool pointInPolygon(const vector<Point>& poly, long double px, long double py) {
    int n = (int)poly.size();
    bool inside = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        long double xi = poly[i].x, yi = poly[i].y;
        long double xj = poly[j].x, yj = poly[j].y;
        if ((yi > py) != (yj > py)) {
            long double xint = xj + (xi - xj) * (py - yj) / (yi - yj);
            if (px < xint) inside = !inside;
        }
    }
    return inside;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int m;
        cin >> m;
        vector<Point> p(m);
        for (int i = 0; i < m; ++i) cin >> p[i].x >> p[i].y;

        vector<vector<bool>> valid(m, vector<bool>(m, false));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < m; ++j) {
                if (i == j) continue;
                int a = i, b = j;
                if (a > b) swap(a, b);
                if (b == a + 1 || (a == 0 && b == m - 1)) {
                    valid[i][j] = true;
                    continue;
                }
                bool ok = true;
                for (int e = 0; e < m; ++e) {
                    int u = e, v = (e + 1) % m;
                    if (u == i || u == j || v == i || v == j) {
                        if ((u == i && v == j) || (u == j && v == i)) continue;
                        if (u == i || v == i) {
                            int other = (u == i) ? v : u;
                            if (onSegment(p[i], p[j], p[other])) { ok = false; break; }
                        }
                        if (u == j || v == j) {
                            int other = (u == j) ? v : u;
                            if (onSegment(p[i], p[j], p[other])) { ok = false; break; }
                        }
                        continue;
                    }
                    if (segIntersect(p[i], p[j], p[u], p[v])) { ok = false; break; }
                }
                if (ok) {
                    long double mx = ((long double)p[i].x + p[j].x) / 2.0L;
                    long double my = ((long double)p[i].y + p[j].y) / 2.0L;
                    if (!pointInPolygon(p, mx, my)) ok = false;
                }
                valid[i][j] = ok;
            }
        }

        vector<vector<double>> dp(m, vector<double>(m, 1e18));
        for (int i = 0; i < m; ++i) dp[i][(i + 1) % m] = 0.0;

        for (int len = 2; len < m; ++len) {
            for (int i = 0; i + len < m; ++i) {
                int j = i + len;
                if (!valid[i][j]) continue;
                for (int k = i + 1; k < j; ++k) {
                    if (valid[i][k] && valid[k][j]) {
                        long long cr = cross(p[i], p[k], p[j]);
                        double area = abs(cr) / 2.0;
                        double cand = max({dp[i][k], dp[k][j], area});
                        if (cand < dp[i][j]) dp[i][j] = cand;
                    }
                }
            }
        }

        cout << fixed << setprecision(1) << dp[0][m - 1] << "\n";
    }
    return 0;
}
