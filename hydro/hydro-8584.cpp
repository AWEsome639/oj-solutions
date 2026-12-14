// Hydro 8584 / luogu P4557  [JSOI2018] War
// ---------------------------------------------------------------------------
// Model.  The territory of a tribe is the set of points lying in some triangle
// spanned by three of its people (triangles may degenerate).  That set is
// exactly the CONVEX HULL of the tribe's points:
//   * every triangle is inside the hull, and
//   * every hull point is a convex combination of <= 3 vertices, i.e. lies in
//     some triangle of the point set.
//
// Tribe 2 is translated by v=(dx,dy), so its territory becomes hull(B)+v.
// War happens iff  hull(A) INTERSECTS (hull(B)+v), touching included, i.e.
//     exists a in hull(A), b in hull(B):  a = b + v   <=>   v = a - b.
// Hence  war  <=>  v belongs to  S = hull(A) + (-hull(B)), the Minkowski sum
// (boundary included).  S is a convex polygon with at most |A|+|B| edges.
//
// Algorithm
//   1. convex hull of A and of B  (Andrew monotone chain, integer cross
//      products, collinear points on an edge are dropped -> strictly convex).
//   2. S = Minkowski sum of hull(A) and -hull(B): the edge multiset of S is the
//      union of the two edge multisets sorted by polar angle.  Both hulls are
//      rotated to start at their bottom-most (min y, tie min x) vertex, which
//      is the same support direction for both, so a single two-pointer merge
//      over the edges is enough.  Equal directions are merged into one edge.
//      The generated vertices are genuine vertices of S, so a final hull pass
//      normalises orientation / removes duplicates (safety net).
//   3. each query: point-in-convex-polygon in O(log |S|) by binary searching
//      the angular sector from S[0]; every test uses >= 0 so that points on
//      the boundary count as inside (as required: "contained including the
//      boundary").
//
// All arithmetic is 64-bit integer.  Coordinates |x|,|y| <= 1e8, so a vertex
// of S has |coord| <= 2e8; every cross product is bounded by
// 2 * (4e8)^2 = 3.2e17 < 9.2e18 = LLONG_MAX: no overflow, no floating point.
//
// Complexity: O((n+m) log(n+m) + q log(n+m)) time, O(n+m) memory.
// Iterative throughout (no recursion), so n = 1e5 cannot overflow the stack.
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

struct Pt {
    long long x, y;
};
static inline Pt operator+(const Pt& a, const Pt& b) { return Pt{a.x + b.x, a.y + b.y}; }
static inline Pt operator-(const Pt& a, const Pt& b) { return Pt{a.x - b.x, a.y - b.y}; }
static inline Pt neg(const Pt& a) { return Pt{-a.x, -a.y}; }
static inline long long crs(const Pt& a, const Pt& b) { return a.x * b.y - a.y * b.x; }
static inline long long crs3(const Pt& o, const Pt& a, const Pt& b) { return crs(a - o, b - o); }
static inline bool eq(const Pt& a, const Pt& b) { return a.x == b.x && a.y == b.y; }
static inline bool lexless(const Pt& a, const Pt& b) { return a.x < b.x || (a.x == b.x && a.y < b.y); }

// strictly convex hull, counter-clockwise, no repeated first vertex
static vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end(), lexless);
    p.erase(unique(p.begin(), p.end(), [](const Pt& a, const Pt& b) { return eq(a, b); }), p.end());
    int n = (int)p.size();
    if (n <= 2) return p;
    vector<Pt> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; ++i) {                       // lower chain
        while (k >= 2 && crs3(h[k - 2], h[k - 1], p[i]) <= 0) --k;
        h[k++] = p[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; --i) {       // upper chain
        while (k >= t && crs3(h[k - 2], h[k - 1], p[i]) <= 0) --k;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}

static int bottomIndex(const vector<Pt>& p) {
    int k = 0;
    for (int i = 1; i < (int)p.size(); ++i)
        if (p[i].y < p[k].y || (p[i].y == p[k].y && p[i].x < p[k].x)) k = i;
    return k;
}

// Minkowski sum of two counter-clockwise strictly convex polygons
static vector<Pt> minkowskiSum(vector<Pt> a, vector<Pt> b) {
    int na = (int)a.size(), nb = (int)b.size();
    if (na == 0 || nb == 0) return vector<Pt>();
    rotate(a.begin(), a.begin() + bottomIndex(a), a.end());
    rotate(b.begin(), b.begin() + bottomIndex(b), b.end());
    vector<Pt> pts;
    pts.reserve(na + nb + 1);
    Pt cur = a[0] + b[0];                               // bottom-most vertex of S
    pts.push_back(cur);
    int i = 0, j = 0;
    while (i < na || j < nb) {
        Pt va = a[(i + 1) % na] - a[i % na];
        Pt vb = b[(j + 1) % nb] - b[j % nb];
        long long c = (i < na && j < nb) ? crs(va, vb) : 0;
        if (j >= nb || (i < na && c > 0)) {             // a's edge has the smaller angle
            cur = cur + va; ++i;
        } else if (i >= na || c < 0) {                  // b's edge has the smaller angle
            cur = cur + vb; ++j;
        } else {                                        // equal directions: one edge
            cur = cur + va + vb; ++i; ++j;
        }
        pts.push_back(cur);
    }
    return convexHull(pts);                             // normalise (drops the duplicate last point)
}

// inclusive point-in-convex-polygon test, O(log n); p is CCW and strictly convex
static bool inConvex(const vector<Pt>& p, const Pt& q) {
    int n = (int)p.size();
    if (n == 0) return false;
    if (n == 1) return eq(p[0], q);
    if (n == 2) return crs3(p[0], p[1], q) == 0 && (q.x >= min(p[0].x, p[1].x) && q.x <= max(p[0].x, p[1].x)) &&
                       (q.y >= min(p[0].y, p[1].y) && q.y <= max(p[0].y, p[1].y));
    if (crs3(p[0], p[1], q) < 0) return false;          // left of the first edge
    if (crs3(p[0], p[n - 1], q) > 0) return false;      // right of the last edge
    int lo = 1, hi = n - 1;
    while (hi - lo > 1) {                               // find the sector of q
        int mid = (lo + hi) >> 1;
        if (crs3(p[0], p[mid], q) >= 0) lo = mid; else hi = mid;
    }
    return crs3(p[lo], p[lo + 1], q) >= 0;              // inside the sector's edge
}

// ---------- defensive fallback for degenerate tribes (all points collinear) --
// The statement guarantees n,m >= 3 and that a tribe is never collinear, so the
// branch below is never taken on legal input; it only keeps the program correct
// (instead of crashing) if a hull degenerates to a point or a segment.
static bool onSeg(const Pt& a, const Pt& b, const Pt& q) {
    if (crs3(a, b, q) != 0) return false;
    return min(a.x, b.x) <= q.x && q.x <= max(a.x, b.x) && min(a.y, b.y) <= q.y && q.y <= max(a.y, b.y);
}
static bool segCross(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
    long long d1 = crs3(a, b, c), d2 = crs3(a, b, d), d3 = crs3(c, d, a), d4 = crs3(c, d, b);
    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0))) return true;
    return onSeg(a, b, c) || onSeg(a, b, d) || onSeg(c, d, a) || onSeg(c, d, b);
}
// do the two closed convex hulls (already translated) meet?  Used only by the
// degenerate branch, where one of them has at most two vertices, so the naive
// O(|P|*|Q|) double loop below stays linear.
static bool hullsMeet(const vector<Pt>& P, const vector<Pt>& Q) {
    for (size_t i = 0; i < Q.size(); ++i) if (inConvex(P, Q[i])) return true;
    for (size_t i = 0; i < P.size(); ++i) if (inConvex(Q, P[i])) return true;
    if (P.size() >= 2 && Q.size() >= 2)
        for (size_t i = 0; i < P.size(); ++i)
            for (size_t j = 0; j < Q.size(); ++j)
                if (segCross(P[i], P[(i + 1) % P.size()], Q[j], Q[(j + 1) % Q.size()])) return true;
    return false;
}

int main() {
    // ---- fast input ----
    static char buf[1 << 26];
    size_t len = fread(buf, 1, sizeof(buf), stdin), pos = 0;
    auto nextInt = [&](long long& out) -> bool {
        while (pos < len && (buf[pos] < '0' || buf[pos] > '9') && buf[pos] != '-') ++pos;
        if (pos >= len) return false;
        bool sgn = false;
        if (buf[pos] == '-') { sgn = true; ++pos; }
        long long v = 0;
        while (pos < len && buf[pos] >= '0' && buf[pos] <= '9') { v = v * 10 + (buf[pos] - '0'); ++pos; }
        out = sgn ? -v : v;
        return true;
    };

    long long n, m, q;
    if (!nextInt(n)) return 0;
    nextInt(m); nextInt(q);
    vector<Pt> A(n), B(m);
    for (long long i = 0; i < n; ++i) { nextInt(A[i].x); nextInt(A[i].y); }
    for (long long i = 0; i < m; ++i) { nextInt(B[i].x); nextInt(B[i].y); }

    vector<Pt> ha = convexHull(A);
    vector<Pt> hb = convexHull(B);

    // output buffer: one character per query
    string out;
    out.resize((size_t)q * 2);
    size_t op = 0;

    if ((int)ha.size() >= 3 && (int)hb.size() >= 3) {
        // --- normal case: S = hull(A) + (-hull(B)), answer = "is v inside S" ---
        vector<Pt> nb(hb.size());
        for (size_t i = 0; i < hb.size(); ++i) nb[i] = neg(hb[i]);
        vector<Pt> s = minkowskiSum(ha, nb);
        for (long long k = 0; k < q; ++k) {
            long long dx, dy;
            nextInt(dx); nextInt(dy);
            out[op++] = inConvex(s, Pt{dx, dy}) ? '1' : '0';
            out[op++] = '\n';
        }
    } else {
        // --- degenerate input (excluded by the statement): plain naive test ---
        for (long long k = 0; k < q; ++k) {
            long long dx, dy;
            nextInt(dx); nextInt(dy);
            vector<Pt> tb = hb;
            for (size_t i = 0; i < tb.size(); ++i) { tb[i].x += dx; tb[i].y += dy; }
            out[op++] = hullsMeet(ha, tb) ? '1' : '0';
            out[op++] = '\n';
        }
    }
    fwrite(out.data(), 1, op, stdout);
    return 0;
}
