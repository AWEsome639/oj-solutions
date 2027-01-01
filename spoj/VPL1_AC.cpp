#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

static inline long long crs(const P &o, const P &a, const P &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        int n; long long R;
        if (scanf("%d %lld", &n, &R) != 2) return 0;
        vector<P> pts(n);
        pts[0].x = 0; pts[0].y = 0;
        for (int i = 1; i < n; ++i) scanf("%lld %lld", &pts[i].x, &pts[i].y);
        long long R2 = R * R;
        bool bad = false;
        for (int i = 0; i < n && !bad; ++i) {
            for (int j = i + 1; j < n && !bad; ++j) {
                long long dx = pts[j].x - pts[i].x, dy = pts[j].y - pts[i].y;
                long long len2 = dx * dx + dy * dy;
                for (int k = 0; k < n; ++k) {
                    if (k == i || k == j) continue;
                    long long px = pts[k].x - pts[i].x, py = pts[k].y - pts[i].y;
                    long long t = px * dx + py * dy;
                    if (t <= 0) {
                        if (px * px + py * py < R2) { bad = true; break; }
                    } else if (t >= len2) {
                        long long qx = pts[k].x - pts[j].x, qy = pts[k].y - pts[j].y;
                        if (qx * qx + qy * qy < R2) { bad = true; break; }
                    } else {
                        long long c = dx * py - dy * px;
                        if (c * c < R2 * len2) { bad = true; break; }
                    }
                }
            }
        }
        if (bad) { printf("NO CONTEST\n"); continue; }
        vector<P> p = pts;
        sort(p.begin(), p.end(), [](const P &a, const P &b) {
            return a.x < b.x || (a.x == b.x && a.y < b.y);
        });
        p.erase(unique(p.begin(), p.end(), [](const P &a, const P &b) {
            return a.x == b.x && a.y == b.y;
        }), p.end());
        int m = (int)p.size();
        if (m < 3) { printf("0.00\n"); continue; }
        vector<P> h;
        h.reserve(2 * m);
        for (int i = 0; i < m; ++i) {
            while (h.size() >= 2 && crs(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
            h.push_back(p[i]);
        }
        size_t lower = h.size();
        for (int i = m - 2; i >= 0; --i) {
            while (h.size() > lower && crs(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
            h.push_back(p[i]);
        }
        h.pop_back();
        __int128 s2 = 0;
        for (size_t i = 0; i < h.size(); ++i) {
            const P &a = h[i], &b = h[(i + 1) % h.size()];
            s2 += (__int128)a.x * b.y - (__int128)a.y * b.x;
        }
        if (s2 < 0) s2 = -s2;
        double area = (double)(long long)(s2 / 2) + ((s2 % 2) ? 0.5 : 0.0);
        printf("%.2f\n", area);
    }
    return 0;
}
