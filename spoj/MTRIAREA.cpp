#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
static long long cross(const Pt& o, const Pt& a, const Pt& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}
static vector<Pt> convex_hull(vector<Pt> p) {
    sort(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    p.erase(unique(p.begin(), p.end(), [](const Pt& a, const Pt& b) {
        return a.x == b.x && a.y == b.y;
    }), p.end());
    int n = (int)p.size();
    if (n <= 1) return p;
    vector<Pt> lo, up;
    for (const auto& q : p) {
        while (lo.size() >= 2 && cross(lo[lo.size()-2], lo.back(), q) <= 0) lo.pop_back();
        lo.push_back(q);
    }
    for (int i = n - 1; i >= 0; i--) {
        const auto& q = p[i];
        while (up.size() >= 2 && cross(up[up.size()-2], up.back(), q) <= 0) up.pop_back();
        up.push_back(q);
    }
    lo.pop_back(); up.pop_back();
    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}
int main() {
    ios::sync_with_stdio(false);
    int n;
    while (cin >> n) {
        if (n == -1) break;
        vector<Pt> pts(n);
        for (int i = 0; i < n; i++) cin >> pts[i].x >> pts[i].y;
        vector<Pt> h = convex_hull(pts);
        int m = (int)h.size();
        if (m < 3) { printf("%.2f\n", 0.0); continue; }
        vector<Pt> d(2 * m);
        for (int i = 0; i < 2 * m; i++) d[i] = h[i % m];
        auto area2 = [&](int i, int j, int k) -> long long {
            long long v = cross(h[i % m], h[j % m], h[k % m]);
            return v >= 0 ? v : -v;
        };
        long long best = 0;
        for (int i = 0; i < m; i++) {
            int k = i + 2;
            for (int j = i + 1; j <= i + m - 2; j++) {
                if (k <= j) k = j + 1;
                while (k + 1 <= i + m - 1 &&
                       area2(i, j, k + 1) >= area2(i, j, k)) k++;
                if (k <= i + m - 1) best = max(best, area2(i, j, k));
            }
        }
        printf("%.2f\n", best / 2.0);
    }
    return 0;
}
