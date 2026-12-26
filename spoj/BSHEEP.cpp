#include <bits/stdc++.h>
using namespace std;

struct Pt { long long x, y; int idx; };

long long cross(const Pt &O, const Pt &A, const Pt &B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        vector<Pt> pts;
        pts.reserve(n);
        for (int i = 1; i <= n; i++) {
            long long x, y;
            scanf("%lld %lld", &x, &y);
            pts.push_back({x, y, i});
        }
        sort(pts.begin(), pts.end(), [](const Pt &a, const Pt &b) {
            if (a.x != b.x) return a.x < b.x;
            if (a.y != b.y) return a.y < b.y;
            return a.idx < b.idx;
        });
        // dedupe coordinates, keep smallest index (first in input order)
        vector<Pt> u;
        for (size_t i = 0; i < pts.size(); i++) {
            if (i == 0 || pts[i].x != pts[i - 1].x || pts[i].y != pts[i - 1].y) u.push_back(pts[i]);
            else {
                // sorted by idx as tiebreak, so previous already has smaller idx
            }
        }
        int m = (int)u.size();
        vector<Pt> hull;
        if (m == 1) {
            hull.push_back(u[0]);
        } else {
            vector<Pt> lower, upper;
            for (int i = 0; i < m; i++) {
                while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower[lower.size() - 1], u[i]) <= 0) lower.pop_back();
                lower.push_back(u[i]);
            }
            for (int i = m - 1; i >= 0; i--) {
                while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper[upper.size() - 1], u[i]) <= 0) upper.pop_back();
                upper.push_back(u[i]);
            }
            lower.pop_back();
            upper.pop_back();
            hull = lower;
            for (size_t i = 0; i < upper.size(); i++) hull.push_back(upper[i]);
        }
        // rotate to start at bottommost then leftmost
        int k = (int)hull.size();
        int best = 0;
        for (int i = 1; i < k; i++) {
            if (hull[i].y < hull[best].y || (hull[i].y == hull[best].y && hull[i].x < hull[best].x)) best = i;
        }
        rotate(hull.begin(), hull.begin() + best, hull.end());
        double per = 0;
        if (k == 1) per = 0;
        else if (k == 2) {
            double dx = (double)(hull[0].x - hull[1].x), dy = (double)(hull[0].y - hull[1].y);
            per = 2.0 * sqrt(dx * dx + dy * dy);
        } else {
            for (int i = 0; i < k; i++) {
                int j = (i + 1) % k;
                double dx = (double)(hull[i].x - hull[j].x), dy = (double)(hull[i].y - hull[j].y);
                per += sqrt(dx * dx + dy * dy);
            }
        }
        printf("%.2f\n", per);
        for (int i = 0; i < k; i++) {
            if (i) printf(" ");
            printf("%d", hull[i].idx);
        }
        printf("\n\n");
    }
    return 0;
}
