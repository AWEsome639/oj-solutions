#include <bits/stdc++.h>
using namespace std;

struct Pair {
    long long mx, my;
    long long dx, dy;
    double ang;
};

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> x(n), y(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &x[i], &y[i]);

    vector<Pair> p;
    p.reserve((size_t)n * (n - 1) / 2);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Pair q;
            q.mx = x[i] + x[j];
            q.my = y[i] + y[j];
            q.dx = x[j] - x[i];
            q.dy = y[j] - y[i];
            q.ang = atan2((double)q.dy, (double)q.dx);
            p.push_back(q);
        }
    }

    sort(p.begin(), p.end(), [](const Pair& a, const Pair& b) {
        if (a.mx != b.mx) return a.mx < b.mx;
        if (a.my != b.my) return a.my < b.my;
        return a.ang < b.ang;
    });

    long long best = 0;
    int m = (int)p.size();
    int i = 0;
    while (i < m) {
        int j = i;
        while (j < m && p[j].mx == p[i].mx && p[j].my == p[i].my) j++;
        for (int a = i; a < j; a++) {
            for (int b = a + 1; b < j; b++) {
                long long cross = p[a].dx * p[b].dy - p[a].dy * p[b].dx;
                if (cross < 0) cross = -cross;
                if (cross > best) best = cross;
            }
        }
        i = j;
    }

    printf("%lld\n", best / 2);
    return 0;
}
// Time: O(n^2 + sum g^2), Memory: O(n^2)
