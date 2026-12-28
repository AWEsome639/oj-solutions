#include <bits/stdc++.h>
using namespace std;
struct Pt {
    long long x, y;
    bool operator<(const Pt& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const Pt& o) const { return x == o.x && y == o.y; }
};
static long long cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
static vector<Pt> convexHull(vector<Pt> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    int n = (int)pts.size();
    if (n <= 1) return pts;
    vector<Pt> lo, up;
    for (int i = 0; i < n; i++) {
        while (lo.size() >= 2 && cross(lo[lo.size()-2], lo.back(), pts[i]) <= 0) lo.pop_back();
        lo.push_back(pts[i]);
    }
    for (int i = n - 1; i >= 0; i--) {
        while (up.size() >= 2 && cross(up[up.size()-2], up.back(), pts[i]) <= 0) up.pop_back();
        up.push_back(pts[i]);
    }
    lo.pop_back(); up.pop_back();
    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}
static int half(const Pt& v) {
    return (v.y > 0 || (v.y == 0 && v.x > 0)) ? 0 : 1;
}
static void reorderLowest(vector<Pt>& p) {
    int n = (int)p.size();
    if (n <= 1) return;
    int pos = 0;
    for (int i = 1; i < n; i++)
        if (p[i].y < p[pos].y || (p[i].y == p[pos].y && p[i].x < p[pos].x)) pos = i;
    rotate(p.begin(), p.begin() + pos, p.end());
}
static long long maxNorm2(vector<Pt> a, vector<Pt> b) {
    reorderLowest(a);
    reorderLowest(b);
    vector<Pt> edges;
    auto addEdges = [&](const vector<Pt>& p) {
        int n = (int)p.size();
        if (n <= 1) return;
        for (int i = 0; i < n; i++) {
            Pt e{p[(i+1)%n].x - p[i].x, p[(i+1)%n].y - p[i].y};
            if (e.x || e.y) edges.push_back(e);
        }
    };
    addEdges(a); addEdges(b);
    sort(edges.begin(), edges.end(), [](const Pt& u, const Pt& v) {
        int hu = half(u), hv = half(v);
        if (hu != hv) return hu < hv;
        long long cr = u.x * v.y - u.y * v.x;
        return cr > 0;
    });
    Pt cur{a[0].x + b[0].x, a[0].y + b[0].y};
    long long best = cur.x * cur.x + cur.y * cur.y;
    for (auto &e : edges) {
        cur.x += e.x; cur.y += e.y;
        long long d = cur.x * cur.x + cur.y * cur.y;
        if (d > best) best = d;
    }
    return best;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n; cin >> n;
        vector<Pt> a, b;
        for (int i = 0; i < n; i++) {
            long long x, y; int c;
            cin >> x >> y >> c;
            if (c == 0) a.push_back({x, y}); else b.push_back({-x, -y});
        }
        vector<Pt> ha = convexHull(a);
        vector<Pt> hb = convexHull(b);
        long long D = maxNorm2(ha, hb);
        long long r = (long long)sqrtl((long double)D);
        while ((__int128)(r + 1) * (r + 1) <= D) r++;
        while ((__int128)r * r > D) r--;
        cout << r << '\n';
    }
    return 0;
}
