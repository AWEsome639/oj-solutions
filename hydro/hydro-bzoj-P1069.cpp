#include <bits/stdc++.h>
using namespace std;
struct Pt { double x, y; };
static double cross(const Pt &a, const Pt &b, const Pt &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<Pt> pts(N);
    for (int i = 0; i < N; i++) cin >> pts[i].x >> pts[i].y;
    sort(pts.begin(), pts.end(), [](const Pt &a, const Pt &b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    // remove exact duplicates
    vector<Pt> uniq;
    for (auto &p : pts) {
        if (uniq.empty() || fabs(uniq.back().x - p.x) > 1e-12 || fabs(uniq.back().y - p.y) > 1e-12)
            uniq.push_back(p);
    }
    pts = uniq;
    int n = (int)pts.size();
    if (n < 4) { cout << "0.000\n"; return 0; }
    vector<Pt> H;
    H.reserve(2 * n);
    for (auto &p : pts) {
        while (H.size() >= 2 && cross(H[H.size() - 2], H.back(), p) <= 1e-12) H.pop_back();
        H.push_back(p);
    }
    size_t lower = H.size();
    for (int i = n - 2; i >= 0; i--) {
        while (H.size() > lower && cross(H[H.size() - 2], H.back(), pts[i]) <= 1e-12) H.pop_back();
        H.push_back(pts[i]);
    }
    H.pop_back();
    int h = (int)H.size();
    if (h < 4) { cout << fixed << setprecision(3) << 0.0 << "\n"; return 0; }
    vector<Pt> P(2 * h);
    for (int i = 0; i < 2 * h; i++) P[i] = H[i % h];
    double best2 = 0; // double area
    for (int a = 0; a < h; a++) {
        for (int c = a + 2; c <= a + h - 2; c++) {
            Pt A = P[a], C = P[c];
            // peak b in [a+1, c-1]
            auto fb = [&](int t) -> double { return fabs(cross(A, C, P[t])); };
            int lo = a + 1, hi = c - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (fb(mid) <= fb(mid + 1)) lo = mid + 1;
                else hi = mid;
            }
            double mb = fb(lo);
            // peak d in [c+1, a+h-1]
            auto fd = [&](int t) -> double { return fabs(cross(A, C, P[t])); };
            lo = c + 1; hi = a + h - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (fd(mid) <= fd(mid + 1)) lo = mid + 1;
                else hi = mid;
            }
            double md = fd(lo);
            if (mb + md > best2) best2 = mb + md;
        }
    }
    cout << fixed << setprecision(3) << best2 / 2.0 << "\n";
    return 0;
}
