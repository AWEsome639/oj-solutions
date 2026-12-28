#include <bits/stdc++.h>
using namespace std;
struct Pt { double x, y; };
static vector<Pt> clipPoly(const vector<Pt>& poly, double a, double b, double c) {
    // keep a*x + b*y <= c
    vector<Pt> res;
    int n = (int)poly.size();
    if (n == 0) return res;
    const double EPS = 1e-10;
    for (int i = 0; i < n; i++) {
        Pt p = poly[i], q = poly[(i + 1) % n];
        double vp = a * p.x + b * p.y - c;
        double vq = a * q.x + b * q.y - c;
        bool inp = vp <= EPS;
        bool inq = vq <= EPS;
        if (inp) res.push_back(p);
        if (inp != inq) {
            double den = vp - vq;
            if (fabs(den) > 1e-18) {
                double t = vp / den;
                res.push_back({p.x + (q.x - p.x) * t, p.y + (q.y - p.y) * t});
            }
        }
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        if (n == 0) break;
        vector<Pt> p(n + 1);
        for (int i = 1; i <= n; i++) cin >> p[i].x >> p[i].y;
        if (n == 1) {
            cout << fixed << setprecision(2) << p[1].x << '\n';
            continue;
        }
        auto topAt = [&](double X) -> double {
            if (X <= p[1].x) return p[1].y;
            if (X >= p[n].x) return p[n].y;
            int lo = 1, hi = n;
            while (hi - lo > 1) {
                int mid = (lo + hi) / 2;
                if (p[mid].x <= X) lo = mid; else hi = mid;
            }
            double t = (X - p[lo].x) / (p[hi].x - p[lo].x);
            return p[lo].y + (p[hi].y - p[lo].y) * t;
        };
        auto feasible = [&](double X) -> bool {
            if (X <= p[1].x) return true;
            double topX = topAt(X);
            double botX = topX - 1.0;
            double minS = p[1].y - 1.0, maxS = p[1].y;
            // initialize polygon rectangle in (s,e)
            vector<Pt> poly = {
                {minS, botX}, {maxS, botX}, {maxS, topX}, {minS, topX}
            };
            double dx = X - p[1].x;
            for (int i = 1; i <= n; i++) {
                if (p[i].x > X + 1e-12) break;
                double lam = (p[i].x - p[1].x) / dx;
                // lower: (1-lam)s + lam e >= p[i].y-1
                poly = clipPoly(poly, -(1.0 - lam), -lam, -(p[i].y - 1.0));
                if (poly.empty()) return false;
                // upper: (1-lam)s + lam e <= p[i].y
                poly = clipPoly(poly, (1.0 - lam), lam, p[i].y);
                if (poly.empty()) return false;
            }
            return !poly.empty();
        };
        if (feasible(p[n].x)) {
            cout << fixed << setprecision(2) << p[n].x << '\n';
        } else {
            double lo = p[1].x, hi = p[n].x;
            for (int it = 0; it < 60; it++) {
                double mid = (lo + hi) / 2.0;
                if (feasible(mid)) lo = mid; else hi = mid;
            }
            cout << fixed << setprecision(2) << lo << '\n';
        }
    }
    return 0;
}
