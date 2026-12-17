#include <bits/stdc++.h>
using namespace std;

struct Diag {
    int mx, my;
    long long len2;
    int dx, dy;
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &x[i], &y[i]);

    size_t P = (size_t)n * (n - 1) / 2;
    vector<Diag> v;
    v.reserve(P);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Diag d;
            d.mx = x[i] + x[j];
            d.my = y[i] + y[j];
            long long dx = (long long)x[j] - x[i];
            long long dy = (long long)y[j] - y[i];
            d.len2 = dx * dx + dy * dy;
            d.dx = (int)dx;
            d.dy = (int)dy;
            v.push_back(d);
        }
    }

    sort(v.begin(), v.end(), [](const Diag &a, const Diag &b) {
        if (a.mx != b.mx) return a.mx < b.mx;
        if (a.my != b.my) return a.my < b.my;
        return a.len2 < b.len2;
    });

    long long best = 0; // twice the doubled area accumulator: store |cross| directly
    size_t m = v.size();
    size_t i = 0;
    while (i < m) {
        size_t j = i + 1;
        while (j < m && v[j].mx == v[i].mx && v[j].my == v[i].my && v[j].len2 == v[i].len2) j++;
        // Every two distinct diagonals in this group are diagonals of a rectangle.
        // Its area is |d1 x d2| / 2.
        for (size_t a = i; a < j; a++) {
            long long ax = v[a].dx, ay = v[a].dy;
            for (size_t b = a + 1; b < j; b++) {
                long long cross = ax * v[b].dy - ay * v[b].dx;
                if (cross < 0) cross = -cross;
                if (cross > best) best = cross;
            }
        }
        i = j;
    }

    printf("%lld\n", best / 2);
    return 0;
}
