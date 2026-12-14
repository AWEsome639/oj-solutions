#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<vector<double>> g(N, vector<double>(N));
    double prod = 1.0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double p;
            scanf("%lf", &p);
            g[i][j] = p;
            if (i < j) prod *= (1.0 - p);
        }
    }
    int n = N - 1;
    vector<vector<double>> L(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            double p = g[i][j];
            double w = (1.0 - p) < 1e-12 ? 1e18 : p / (1.0 - p);
            if (j < n) L[i][j] = -w;
            L[i][i] += w;
        }
    }
    double det = 1.0;
    for (int i = 0; i < n; ++i) {
        int piv = i;
        for (int r = i + 1; r < n; ++r)
            if (fabs(L[r][i]) > fabs(L[piv][i])) piv = r;
        if (fabs(L[piv][i]) < 1e-12) { det = 0.0; break; }
        if (piv != i) { swap(L[piv], L[i]); det = -det; }
        det *= L[i][i];
        for (int r = i + 1; r < n; ++r) {
            double f = L[r][i] / L[i][i];
            for (int c = i; c < n; ++c) L[r][c] -= f * L[i][c];
        }
    }
    double ans = det * prod;
    printf("%.10f\n", ans);
    return 0;
}
// Time: O(N^3), Memory: O(N^2)
