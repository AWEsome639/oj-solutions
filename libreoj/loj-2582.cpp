#include <bits/stdc++.h>
using namespace std;

struct P { long long x, y; };

long long cross(const P &a, const P &b, const P &c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int main() {
    int n;
    scanf("%d", &n);
    vector<P> p(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &p[i].x, &p[i].y);
    sort(p.begin(), p.end(), [](const P &a, const P &b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    vector<P> h;
    for (int i = 0; i < n; i++) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }
    int lower = h.size() + 1;
    for (int i = n - 2; i >= 0; i--) {
        while ((int)h.size() >= lower && cross(h[h.size() - 2], h.back(), p[i]) <= 0) h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    int m = h.size();
    if (m <= 2) { printf("0.00\n"); return 0; }
    double ans = 1e18;
    int j = 1;
    for (int i = 0; i < m; i++) {
        P a = h[i], b = h[(i + 1) % m];
        long long dx = b.x - a.x, dy = b.y - a.y;
        long long len2 = dx * dx + dy * dy;
        while (true) {
            long long cj = dx * (h[j].y - a.y) - dy * (h[j].x - a.x);
            int nj = (j + 1) % m;
            long long cn = dx * (h[nj].y - a.y) - dy * (h[nj].x - a.x);
            if (cn > cj) j = nj; else break;
        }
        long long cj = dx * (h[j].y - a.y) - dy * (h[j].x - a.x);
        double w = fabs((double)cj) / sqrt((double)len2);
        if (w < ans) ans = w;
    }
    printf("%.2f\n", ans / 2.0);
    return 0;
}
// Time: O(n log n), Memory: O(n)
