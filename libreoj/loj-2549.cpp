#include <bits/stdc++.h>
using namespace std;

/* Territory.
   The territory of one tribe is exactly the closed convex hull of its points,
   so after shifting tribe B by d a conflict happens iff d lies in
   conv(A) + (-conv(B)).  Both hulls are built, their Minkowski sum is taken in
   linear time, and every query is answered with an O(log n) point location. */

struct Pt {
    long long x, y;
    bool operator<(const Pt& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const Pt& o) const { return x == o.x && y == o.y; }
};

static inline long long cross3(const Pt& o, const Pt& a, const Pt& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

static inline long long crossv(const Pt& a, const Pt& b) {
    return a.x * b.y - a.y * b.x;
}

static inline long long dotv(const Pt& a, const Pt& b) {
    return a.x * b.x + a.y * b.y;
}

vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = (int)p.size();
    if (n < 3) return p;
    vector<Pt> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k >= 2 && cross3(h[k - 2], h[k - 1], p[i]) <= 0) --k;
        h[k++] = p[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; --i) {
        while (k >= t && cross3(h[k - 2], h[k - 1], p[i]) <= 0) --k;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}

int startIndex(const vector<Pt>& p) {
    int best = 0;
    for (int i = 1; i < (int)p.size(); ++i)
        if (p[i].y < p[best].y || (p[i].y == p[best].y && p[i].x < p[best].x)) best = i;
    return best;
}

vector<Pt> minkowski(const vector<Pt>& a, const vector<Pt>& b) {
    int n = (int)a.size(), m = (int)b.size();
    int i0 = startIndex(a), j0 = startIndex(b);
    vector<Pt> res;
    Pt cur;
    cur.x = a[i0].x + b[j0].x;
    cur.y = a[i0].y + b[j0].y;
    res.push_back(cur);
    int i = 0, j = 0;
    while (i < n || j < m) {
        Pt e1, e2;
        bool has1 = (i < n), has2 = (j < m);
        if (has1) {
            const Pt& p1 = a[(i0 + i) % n];
            const Pt& p2 = a[(i0 + i + 1) % n];
            e1.x = p2.x - p1.x; e1.y = p2.y - p1.y;
        }
        if (has2) {
            const Pt& q1 = b[(j0 + j) % m];
            const Pt& q2 = b[(j0 + j + 1) % m];
            e2.x = q2.x - q1.x; e2.y = q2.y - q1.y;
        }
        if (!has2) {
            cur.x += e1.x; cur.y += e1.y; ++i;
        } else if (!has1) {
            cur.x += e2.x; cur.y += e2.y; ++j;
        } else {
            long long c = crossv(e1, e2);
            if (c > 0) { cur.x += e1.x; cur.y += e1.y; ++i; }
            else if (c < 0) { cur.x += e2.x; cur.y += e2.y; ++j; }
            else { cur.x += e1.x + e2.x; cur.y += e1.y + e2.y; ++i; ++j; }
        }
        res.push_back(cur);
    }
    res.pop_back();   /* the last point repeats the first one */
    return res;
}

/* inside or on the boundary of a counter clockwise convex polygon */
bool insideConvex(const vector<Pt>& v, const Pt& p) {
    int k = (int)v.size();
    if (k == 0) return false;
    if (k == 1) return p == v[0];
    if (k == 2) {
        if (cross3(v[0], v[1], p) != 0) return false;
        return dotv(Pt{v[1].x - v[0].x, v[1].y - v[0].y}, Pt{p.x - v[0].x, p.y - v[0].y}) >= 0 &&
               dotv(Pt{v[1].x - v[0].x, v[1].y - v[0].y}, Pt{p.x - v[1].x, p.y - v[1].y}) <= 0;
    }
    if (cross3(v[0], v[1], p) < 0) return false;
    if (cross3(v[0], v[k - 1], p) > 0) return false;
    int lo = 1, hi = k - 1;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (cross3(v[0], v[mid], p) >= 0) lo = mid; else hi = mid - 1;
    }
    if (lo == k - 1) {
        Pt d{v[k - 1].x - v[0].x, v[k - 1].y - v[0].y};
        long long t1 = dotv(d, Pt{p.x - v[0].x, p.y - v[0].y});
        long long t2 = dotv(d, Pt{p.x - v[k - 1].x, p.y - v[k - 1].y});
        return t1 >= 0 && t2 <= 0;
    }
    return cross3(v[lo], v[lo + 1], p) >= 0;
}

int main() {
    int n, m, q;
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    vector<Pt> pa(n), pb(m);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &pa[i].x, &pa[i].y);
    for (int i = 0; i < m; ++i) {
        scanf("%lld %lld", &pb[i].x, &pb[i].y);
        pb[i].x = -pb[i].x;
        pb[i].y = -pb[i].y;
    }
    vector<Pt> ha = convexHull(pa);
    vector<Pt> hb = convexHull(pb);
    vector<Pt> sum = minkowski(ha, hb);

    string out;
    out.reserve((size_t)q * 2 + 2);
    for (int i = 0; i < q; ++i) {
        Pt d;
        scanf("%lld %lld", &d.x, &d.y);
        out += insideConvex(sum, d) ? '1' : '0';
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
