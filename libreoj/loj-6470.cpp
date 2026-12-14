#include <bits/stdc++.h>
using namespace std;

typedef long double ld;

struct P { ld x, y; };

ld cross(P a, P b) { return a.x * b.y - a.y * b.x; }
P sub(P a, P b) { return {a.x - b.x, a.y - b.y}; }
ld dist(P a, P b) { return hypotl(a.x - b.x, a.y - b.y); }

ld orient(P a, P b, P c) { return cross(sub(b, a), sub(c, a)); }

bool onSeg(P a, P b, P p) {
    if (fabsl(orient(a, b, p)) > 1e-9) return false;
    return p.x >= min(a.x, b.x) - 1e-9 && p.x <= max(a.x, b.x) + 1e-9 &&
           p.y >= min(a.y, b.y) - 1e-9 && p.y <= max(a.y, b.y) + 1e-9;
}

bool segIntersect(P a, P b, P c, P d) {
    ld o1 = orient(a, b, c);
    ld o2 = orient(a, b, d);
    ld o3 = orient(c, d, a);
    ld o4 = orient(c, d, b);
    if (o1 * o2 < -1e-9 && o3 * o4 < -1e-9) return true;
    if (fabsl(o1) <= 1e-9 && onSeg(a, b, c)) return true;
    if (fabsl(o2) <= 1e-9 && onSeg(a, b, d)) return true;
    if (fabsl(o3) <= 1e-9 && onSeg(c, d, a)) return true;
    if (fabsl(o4) <= 1e-9 && onSeg(c, d, b)) return true;
    return false;
}

bool samePt(P a, P b) { return fabsl(a.x - b.x) < 1e-9 && fabsl(a.y - b.y) < 1e-9; }

bool inside(vector<P>& poly, P p) {
    int n = poly.size();
    bool in = false;
    for (int i = 0; i < n; i++) {
        P a = poly[i], b = poly[(i + 1) % n];
        if (onSeg(a, b, p)) return true;
        if ((a.y > p.y) != (b.y > p.y)) {
            ld x = (b.x - a.x) * (p.y - a.y) / (b.y - a.y) + a.x;
            if (p.x < x) in = !in;
        }
    }
    return in;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<P> poly(n);
    for (int i = 0; i < n; i++) {
        scanf("%Lf %Lf", &poly[i].x, &poly[i].y);
    }
    ld ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            bool ok = true;
            for (int k = 0; k < n; k++) {
                P c = poly[k], d = poly[(k + 1) % n];
                if (samePt(c, poly[i]) || samePt(c, poly[j]) ||
                    samePt(d, poly[i]) || samePt(d, poly[j])) continue;
                if (segIntersect(poly[i], poly[j], c, d)) { ok = false; break; }
            }
            if (!ok) continue;
            P mid = {(poly[i].x + poly[j].x) / 2, (poly[i].y + poly[j].y) / 2};
            if (inside(poly, mid)) {
                ans = max(ans, dist(poly[i], poly[j]));
            }
        }
    }
    printf("%.9Lf\n", ans);
    return 0;
}
// Time: O(n^3), Memory: O(n)
