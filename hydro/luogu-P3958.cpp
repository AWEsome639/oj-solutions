#include <bits/stdc++.h>
using namespace std;

static int par[1005];
static bool mark[1005];

int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        long long h, r;
        scanf("%d %lld %lld", &n, &h, &r);
        vector<long long> x(n), y(n), z(n);
        for (int i = 0; i < n; ++i) {
            scanf("%lld %lld %lld", &x[i], &y[i], &z[i]);
            par[i] = i;
            mark[i] = false;
        }

        // two holes touch when dist <= 2*r, compare squared values
        unsigned long long lim = (unsigned long long)(2 * r) * (unsigned long long)(2 * r);

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                long long dx = x[i] - x[j];
                long long dy = y[i] - y[j];
                long long dz = z[i] - z[j];
                unsigned long long ux = dx < 0 ? (unsigned long long)(-dx) : (unsigned long long)dx;
                unsigned long long uy = dy < 0 ? (unsigned long long)(-dy) : (unsigned long long)dy;
                unsigned long long uz = dz < 0 ? (unsigned long long)(-dz) : (unsigned long long)dz;
                unsigned long long d2 = ux * ux + uy * uy + uz * uz;
                if (d2 <= lim) {
                    int a = findRoot(i);
                    int b = findRoot(j);
                    if (a != b) par[a] = b;
                }
            }
        }

        // mark the sets that reach the bottom surface
        for (int i = 0; i < n; ++i) {
            if (z[i] <= r) mark[findRoot(i)] = true;
        }

        bool ok = false;
        for (int i = 0; i < n; ++i) {
            if (z[i] + r >= h && mark[findRoot(i)]) {
                ok = true;
                break;
            }
        }

        puts(ok ? "Yes" : "No");
    }
    return 0;
}
