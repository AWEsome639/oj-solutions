#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<double> w(n);
    for (int i = 0; i < n; ++i) scanf("%lf", &w[i]);
    int v0;
    scanf("%d", &v0);
    double rho;
    scanf("%lf", &rho);
    int V = n + 1;
    int stop = n;
    const double NEG = -1e100;
    vector<vector<double>> g(V, vector<double>(V, NEG));
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x; --y;
        if (w[y] > g[x][y]) g[x][y] = w[y];
    }
    for (int i = 0; i < V; ++i) g[i][stop] = max(g[i][stop], 0.0);
    g[stop][stop] = 0.0;
    double pw = rho;
    vector<vector<double>> ng(V, vector<double>(V, NEG));
    for (int it = 0; it < 27; ++it) {
        for (int i = 0; i < V; ++i) {
            for (int j = 0; j < V; ++j) ng[i][j] = NEG;
            for (int k = 0; k < V; ++k) {
                double gik = g[i][k];
                if (gik <= NEG / 2) continue;
                for (int j = 0; j < V; ++j) {
                    double gkj = g[k][j];
                    if (gkj <= NEG / 2) continue;
                    double val = gik + pw * gkj;
                    if (val > ng[i][j]) ng[i][j] = val;
                }
            }
        }
        g.swap(ng);
        pw *= pw;
    }
    double best = 0.0;
    for (int j = 0; j < V; ++j) if (g[v0 - 1][j] > best) best = g[v0 - 1][j];
    double ans = w[v0 - 1] + rho * best;
    printf("%.1f\n", ans);
    return 0;
}
