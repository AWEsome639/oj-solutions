#include <bits/stdc++.h>
using namespace std;

static int dsu[55];
static int findp(int x) { while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; } return x; }

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<vector<double>> g(N, vector<double>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            scanf("%lf", &g[i][j]);
    for (int i = 0; i < N; ++i) dsu[i] = i;
    long double Q = 1.0L;
    bool bad = false;
    struct E { int u, v; long double w; };
    vector<E> edges;
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            double p = g[i][j];
            if (p >= 1.0 - 1e-9) {
                int a = findp(i), b = findp(j);
                if (a == b) bad = true;
                else dsu[a] = b;
            } else if (p > 1e-12) {
                Q *= (long double)(1.0 - p);
                edges.push_back(E{i, j, (long double)p / (long double)(1.0 - p)});
            }
        }
    }
    if (bad) { printf("0.0000000000\n"); return 0; }
    int id[55], comp = 0;
    memset(id, -1, sizeof(id));
    for (int i = 0; i < N; ++i) {
        int r = findp(i);
        if (id[r] == -1) id[r] = comp++;
    }
    if (comp == 1) {
        double ans = (double)Q;
        printf("%.10f\n", ans);
        return 0;
    }
    int m = comp - 1;
    vector<vector<long double>> L(m, vector<long double>(m, 0.0L));
    for (size_t k = 0; k < edges.size(); ++k) {
        int a = id[findp(edges[k].u)], b = id[findp(edges[k].v)];
        if (a == b) continue;
        long double w = edges[k].w;
        if (a < m) L[a][a] += w;
        if (b < m) L[b][b] += w;
        if (a < m && b < m) { L[a][b] -= w; L[b][a] -= w; }
    }
    long double det = 1.0L;
    for (int i = 0; i < m; ++i) {
        int piv = i;
        for (int r = i + 1; r < m; ++r)
            if (fabsl(L[r][i]) > fabsl(L[piv][i])) piv = r;
        if (fabsl(L[piv][i]) < 1e-24L) { det = 0.0L; break; }
        if (piv != i) { swap(L[piv], L[i]); det = -det; }
        det *= L[i][i];
        for (int r = i + 1; r < m; ++r) {
            long double f = L[r][i] / L[i][i];
            if (fabsl(f) < 1e-30L) continue;
            for (int c = i; c < m; ++c) L[r][c] -= f * L[i][c];
        }
    }
    long double ans = det * Q;
    if (ans < 0 && ans > -1e-12L) ans = 0;
    printf("%.10f\n", (double)ans);
    return 0;
}
