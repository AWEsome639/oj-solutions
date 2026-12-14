#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    vector<double> w(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lf", &w[i]);
    int v0;
    scanf("%d", &v0);
    double rho;
    scanf("%lf", &rho);
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        g[x].push_back(y);
    }
    vector<double> f = w, nf(n + 1);
    for (int it = 0; it < 30000; it++) {
        double md = 0.0;
        for (int u = 1; u <= n; u++) {
            double best = 0.0;
            for (int v : g[u]) best = max(best, f[v]);
            nf[u] = w[u] + rho * best;
            md = max(md, fabs(nf[u] - f[u]));
        }
        f = nf;
        if (md < 1e-10) break;
    }
    printf("%.1f\n", f[v0]);
    return 0;
}
// Time: O(I m), Memory: O(n + m)
