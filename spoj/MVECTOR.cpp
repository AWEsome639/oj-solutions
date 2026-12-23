#include <bits/stdc++.h>

using namespace std;

struct Vec {
    long long x, y;
};

static inline long long crs(const Vec &a, const Vec &b) {
    return a.x * b.y - a.y * b.x;
}

static inline long long dt(const Vec &a, const Vec &b) {
    return a.x * b.x + a.y * b.y;
}

// true for directions in the upper half plane (positive x axis counts as upper)
static inline bool upper(const Vec &a) {
    return (a.y > 0) || (a.y == 0 && a.x > 0);
}

// directions in counter-clockwise order, starting at the positive x axis
static bool cmpAngle(const Vec &a, const Vec &b) {
    bool ha = upper(a), hb = upper(b);
    if (ha != hb) return ha > hb;
    return crs(a, b) > 0;
}

// angle difference from a to b is in (0, 180]
// equivalently b is strictly counter-clockwise of a, or exactly opposite to a
static inline bool withinHalf(const Vec &a, const Vec &b) {
    long long c1 = crs(a, b);
    if (c1 != 0) return c1 > 0;
    return dt(a, b) < 0;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Vec> v(n);
    for (int i = 0; i < n; i++) {
        long long x, y;
        if (scanf("%lld %lld", &x, &y) != 2) return 0;
        v[i].x = x;
        v[i].y = y;
    }

    sort(v.begin(), v.end(), cmpAngle);

    // every candidate subset is one open half plane of 180 degrees, and its
    // boundary only changes when it passes a vector or the opposite of a vector
    vector<Vec> rays(2 * n);
    for (int i = 0; i < n; i++) {
        rays[i] = v[i];
        rays[i + n].x = -v[i].x;
        rays[i + n].y = -v[i].y;
    }
    sort(rays.begin(), rays.end(), cmpAngle);

    // doubled list of vectors, so a half plane never has to wrap around
    vector<long long> px(2 * n + 1, 0), py(2 * n + 1, 0);
    for (int i = 0; i < 2 * n; i++) {
        const Vec &c = v[i % n];
        px[i + 1] = px[i] + c.x;
        py[i + 1] = py[i] + c.y;
    }

    long long best = 0;
    int lo = 0, hi = 0;

    for (int r = 0; r < 2 * n; r++) {
        const Vec &d = rays[r];

        // lower boundary: skip the vectors lying exactly on direction d
        while (lo < n) {
            const Vec &c = v[lo];
            if (crs(d, c) == 0 && dt(d, c) > 0) lo++;
            else break;
        }

        if (hi < lo) hi = lo;
        int limit = lo + n;
        if (limit > 2 * n) limit = 2 * n;

        // upper boundary: sweep forward while the angle difference stays in (0, 180]
        while (hi < limit) {
            if (withinHalf(d, v[hi % n])) hi++;
            else break;
        }

        long long sx = px[hi] - px[lo];
        long long sy = py[hi] - py[lo];
        long long w = sx * sx + sy * sy;
        if (w > best) best = w;
    }

    printf("%lld\n", best);
    return 0;
}
