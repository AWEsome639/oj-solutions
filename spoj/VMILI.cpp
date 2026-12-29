#include <bits/stdc++.h>
using namespace std;
struct P { long long x, y; int id; };
long long cross(const P& o, const P& a, const P& b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<P> pts(N);
    for (int i = 0; i < N; i++) { cin >> pts[i].x >> pts[i].y; pts[i].id = i; }
    sort(pts.begin(), pts.end(), [](const P& a, const P& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    vector<char> dead(N, 0);
    int ans = 0;
    while (true) {
        vector<int> alive;
        for (int i = 0; i < N; i++) if (!dead[i]) alive.push_back(i);
        if (alive.size() < 3) break;
        vector<int> lower, upper;
        for (size_t k = 0; k < alive.size(); k++) {
            int idx = alive[k];
            while (lower.size() >= 2 && cross(pts[lower[lower.size() - 2]], pts[lower.back()], pts[idx]) < 0) lower.pop_back();
            lower.push_back(idx);
        }
        for (int k = (int)alive.size() - 1; k >= 0; k--) {
            int idx = alive[k];
            while (upper.size() >= 2 && cross(pts[upper[upper.size() - 2]], pts[upper.back()], pts[idx]) < 0) upper.pop_back();
            upper.push_back(idx);
        }
        vector<int> boundary = lower;
        for (size_t k = 0; k < upper.size(); k++) boundary.push_back(upper[k]);
        sort(boundary.begin(), boundary.end());
        boundary.erase(unique(boundary.begin(), boundary.end()), boundary.end());
        // compute area of boundary polygon in order (convex hull with collinear points):
        // build ordered hull using lower + reversed upper without duplicate endpoints
        vector<int> hull;
        for (size_t k = 0; k < lower.size(); k++) hull.push_back(lower[k]);
        for (int k = (int)upper.size() - 2; k >= 1; k--) hull.push_back(upper[k]);
        // Note: if all collinear, hull may contain duplicates; compute signed area
        long long area2 = 0;
        for (size_t k = 0; k < hull.size(); k++) {
            const P& a = pts[hull[k]];
            const P& b = pts[hull[(k + 1) % hull.size()]];
            area2 += a.x * b.y - a.y * b.x;
        }
        if (area2 == 0) break;
        ans++;
        for (size_t k = 0; k < boundary.size(); k++) dead[boundary[k]] = 1;
    }
    cout << ans << "\n";
    return 0;
}
