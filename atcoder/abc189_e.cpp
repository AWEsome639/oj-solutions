#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<long long> X(n), Y(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &X[i], &Y[i]);
    int m; scanf("%d", &m);
    long long a = 1, b = 0, c = 0, d = 1, e = 0, f = 0;
    vector<array<long long, 6>> hist;
    hist.push_back({a, b, c, d, e, f});
    for (int qi = 0; qi < m; qi++) {
        int t; scanf("%d", &t);
        long long na, nb, nc, nd, ne, nf;
        if (t == 1) { na = c; nb = d; nc = -a; nd = -b; ne = f; nf = -e; }
        else if (t == 2) { na = -c; nb = -d; nc = a; nd = b; ne = -f; nf = e; }
        else if (t == 3) { long long p; scanf("%lld", &p); na = -a; nb = -b; nc = c; nd = d; ne = 2 * p - e; nf = f; }
        else { long long p; scanf("%lld", &p); na = a; nb = b; nc = -c; nd = -d; ne = e; nf = 2 * p - f; }
        a = na; b = nb; c = nc; d = nd; e = ne; f = nf;
        hist.push_back({a, b, c, d, e, f});
    }
    int q; scanf("%d", &q);
    while (q--) {
        int i, k; scanf("%d %d", &i, &k); k--;
        auto &h = hist[i];
        long long nx = h[0] * X[k] + h[1] * Y[k] + h[4];
        long long ny = h[2] * X[k] + h[3] * Y[k] + h[5];
        printf("%lld %lld\n", nx, ny);
    }
    return 0;
}
