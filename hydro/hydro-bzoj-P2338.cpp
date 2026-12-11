#include <bits/stdc++.h>
using namespace std;

/*
 * bzoj P2338 / HNOI2011 "count rectangles"
 *
 * n points, coordinates in [-1e8, 1e8], n <= 1500.
 * Find the maximum area of a rectangle whose 4 corners are input points.
 *
 * A quadruple of points is a rectangle iff its two diagonals
 *   (a) share the same midpoint, and
 *   (b) have the same length.
 * Both conditions are integer-exact: doubled midpoint (x1+x2, y1+y2)
 * and squared diagonal length (dx*dx + dy*dy).
 *
 * So enumerate all n*(n-1)/2 diagonals, sort by the triple
 * (sx, sy, len2), and inside every equal-triple group try every pair
 * of diagonals.  Area = |d1 x d2| / 2 (cross product of the two
 * diagonals), which is exactly the integer rectangle area.
 */

struct Diag {
    long long sx, sy, len2;  // doubled midpoint + squared length
    int dx, dy;              // diagonal vector
    bool operator<(const Diag &o) const {
        if (sx != o.sx) return sx < o.sx;
        if (sy != o.sy) return sy < o.sy;
        return len2 < o.len2;
    }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n < 4) {
        printf("0\n");
        return 0;
    }
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lld %lld", &x[i], &y[i]) != 2) return 0;
    }

    const long long m = (long long)n * (n - 1) / 2;
    vector<Diag> v;
    v.reserve((size_t)m);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];
            Diag d;
            d.sx = x[i] + x[j];
            d.sy = y[i] + y[j];
            d.len2 = dx * dx + dy * dy;
            d.dx = (int)dx;
            d.dy = (int)dy;
            v.push_back(d);
        }
    }
    sort(v.begin(), v.end());

    long long bestCross = 0;
    size_t s = 0;
    const size_t N = v.size();
    while (s < N) {
        size_t e = s + 1;
        while (e < N && v[e].sx == v[s].sx && v[e].sy == v[s].sy &&
               v[e].len2 == v[s].len2)
            e++;
        if (e - s >= 2) {
            for (size_t a = s; a < e; a++) {
                for (size_t b = a + 1; b < e; b++) {
                    long long cr = (long long)v[a].dx * v[b].dy -
                                   (long long)v[a].dy * v[b].dx;
                    if (cr < 0) cr = -cr;
                    if (cr > bestCross) bestCross = cr;
                }
            }
        }
        s = e;
    }
    printf("%lld\n", bestCross / 2);
    return 0;
}
