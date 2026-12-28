#include <bits/stdc++.h>
using namespace std;
struct Pt { long long x, y; bool operator<(const Pt& o) const { return x != o.x ? x < o.x : y < o.y; } bool operator==(const Pt& o) const { return x == o.x && y == o.y; } };
static long long cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
static vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1) return p;
    vector<Pt> h(2 * p.size());
    size_t k = 0;
    for (size_t i = 0; i < p.size(); i++) {
        while (k >= 2 && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    size_t lim = k + 1;
    for (int i = (int)p.size() - 2; i >= 0; i--) {
        while (k >= lim && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}
static bool onSeg(const Pt& a, const Pt& b, const Pt& p) {
    return cross(a, b, p) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}
static int sgn(long long v) { return (v > 0) - (v < 0); }
static bool segIntersect(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
    long long c1 = cross(a, b, c), c2 = cross(a, b, d);
    long long c3 = cross(c, d, a), c4 = cross(c, d, b);
    if (((c1 > 0 && c2 < 0) || (c1 < 0 && c2 > 0)) && ((c3 > 0 && c4 < 0) || (c3 < 0 && c4 > 0))) return true;
    if (c1 == 0 && onSeg(a, b, c)) return true;
    if (c2 == 0 && onSeg(a, b, d)) return true;
    if (c3 == 0 && onSeg(c, d, a)) return true;
    if (c4 == 0 && onSeg(c, d, b)) return true;
    return false;
}
static bool pointInConvex(const vector<Pt>& poly, const Pt& p) {
    int n = (int)poly.size();
    if (n == 0) return false;
    for (int i = 0; i < n; i++) {
        if (cross(poly[i], poly[(i+1)%n], p) < 0) return false;
    }
    return true;
}
static bool polysIntersect(const vector<Pt>& A, const vector<Pt>& B) {
    // bounding boxes
    long long aminx=LLONG_MAX, amaxx=LLONG_MIN, aminy=LLONG_MAX, amaxy=LLONG_MIN;
    for (auto& p : A) { aminx=min(aminx,p.x); amaxx=max(amaxx,p.x); aminy=min(aminy,p.y); amaxy=max(amaxy,p.y); }
    long long bminx=LLONG_MAX, bmaxx=LLONG_MIN, bminy=LLONG_MAX, bmaxy=LLONG_MIN;
    for (auto& p : B) { bminx=min(bminx,p.x); bmaxx=max(bmaxx,p.x); bminy=min(bminy,p.y); bmaxy=max(bmaxy,p.y); }
    if (amaxx < bminx || bmaxx < aminx || amaxy < bminy || bmaxy < aminy) return false;
    for (size_t i = 0; i < A.size(); i++)
        for (size_t j = 0; j < B.size(); j++)
            if (segIntersect(A[i], A[(i+1)%A.size()], B[j], B[(j+1)%B.size()])) return true;
    if (pointInConvex(A, B[0])) return true;
    if (pointInConvex(B, A[0])) return true;
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int D, P, caseNo = 0;
    while (cin >> D >> P) {
        if (D == 0 && P == 0) break;
        caseNo++;
        vector<Pt> ptsD, ptsP;
        auto readRect = [&](vector<Pt>& v) {
            long long x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            v.push_back({x1,y1}); v.push_back({x1,y2});
            v.push_back({x2,y1}); v.push_back({x2,y2});
        };
        for (int i = 0; i < D; i++) readRect(ptsD);
        for (int i = 0; i < P; i++) readRect(ptsP);
        vector<Pt> hD = convexHull(ptsD), hP = convexHull(ptsP);
        bool inter = polysIntersect(hD, hP);
        if (caseNo > 1) cout << '\n';
        cout << "Case " << caseNo << ": ";
        if (inter) cout << "It is not possible to separate the two groups of vendors.\n";
        else cout << "It is possible to separate the two groups of vendors.\n";
    }
    return 0;
}
