#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; };
static inline long long dist2(const Pt &a, const Pt &b) {
    __int128 dx = (__int128)a.x - b.x;
    __int128 dy = (__int128)a.y - b.y;
    return (long long)(dx * dx + dy * dy);
}
vector<Pt> pts, tmp;
long long closestRec(int l, int r) {
    if (r - l <= 3) {
        long long best = LLONG_MAX;
        for (int i = l; i < r; ++i)
            for (int j = i + 1; j < r; ++j) {
                long long d = dist2(pts[i], pts[j]);
                if (d < best) best = d;
            }
        sort(pts.begin() + l, pts.begin() + r, [](const Pt &a, const Pt &b) {
            if (a.y != b.y) return a.y < b.y;
            return a.x < b.x;
        });
        return best;
    }
    int mid = (l + r) >> 1;
    long long midx = pts[mid].x;
    long long dl = closestRec(l, mid);
    long long dr = closestRec(mid, r);
    long long d = min(dl, dr);
    // merge by y
    int i = l, j = mid, k = l;
    while (i < mid && j < r) {
        if (pts[i].y < pts[j].y || (pts[i].y == pts[j].y && pts[i].x <= pts[j].x)) tmp[k++] = pts[i++];
        else tmp[k++] = pts[j++];
    }
    while (i < mid) tmp[k++] = pts[i++];
    while (j < r) tmp[k++] = pts[j++];
    for (int t = l; t < r; ++t) pts[t] = tmp[t];
    vector<Pt> strip;
    strip.reserve(r - l);
    for (int t = l; t < r; ++t) {
        __int128 dx = (__int128)pts[t].x - midx;
        if (dx * dx < (__int128)d) strip.push_back(pts[t]);
    }
    for (size_t a = 0; a < strip.size(); ++a) {
        for (size_t b = a + 1; b < strip.size(); ++b) {
            __int128 dy = (__int128)strip[b].y - strip[a].y;
            if (dy * dy >= (__int128)d) break;
            long long dd = dist2(strip[a], strip[b]);
            if (dd < d) d = dd;
        }
    }
    return d;
}
__int128 cross(const Pt &o, const Pt &a, const Pt &b) {
    return ((__int128)a.x - o.x) * ((__int128)b.y - o.y) - ((__int128)a.y - o.y) * ((__int128)b.x - o.x);
}
__int128 area2(const Pt &a, const Pt &b, const Pt &c) {
    __int128 v = cross(a, b, c);
    return v < 0 ? -v : v;
}
long long diameter2(vector<Pt> hull) {
    int n = (int)hull.size();
    if (n <= 1) return 0;
    if (n == 2) return dist2(hull[0], hull[1]);
    long long ans = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (area2(hull[i], hull[ni], hull[(j + 1) % n]) > area2(hull[i], hull[ni], hull[j])) j = (j + 1) % n;
        long long a = dist2(hull[i], hull[j]);
        long long b = dist2(hull[ni], hull[j]);
        if (a > ans) ans = a;
        if (b > ans) ans = b;
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    pts.resize(n);
    for (int i = 0; i < n; ++i) cin >> pts[i].x >> pts[i].y;
    // copy for hull
    vector<Pt> sorted = pts;
    sort(sorted.begin(), sorted.end(), [](const Pt &a, const Pt &b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    sorted.erase(unique(sorted.begin(), sorted.end(), [](const Pt &a, const Pt &b) {
        return a.x == b.x && a.y == b.y;
    }), sorted.end());
    // convex hull (monotone chain, CCW, strictly convex)
    vector<Pt> hull;
    hull.reserve(sorted.size() * 2);
    for (const Pt &p : sorted) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull.back(), p) <= 0) hull.pop_back();
        hull.push_back(p);
    }
    size_t lower = hull.size();
    for (int i = (int)sorted.size() - 2; i >= 0; --i) {
        while (hull.size() > lower && cross(hull[hull.size() - 2], hull.back(), sorted[i]) <= 0) hull.pop_back();
        hull.push_back(sorted[i]);
    }
    if (hull.size() > 1) hull.pop_back();
    long long maxD = diameter2(hull);
    // closest pair: sorted by x
    sort(pts.begin(), pts.end(), [](const Pt &a, const Pt &b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    tmp.resize(n);
    long long minD = closestRec(0, n);
    cout << minD << ' ' << maxD << '\n';
    return 0;
}
