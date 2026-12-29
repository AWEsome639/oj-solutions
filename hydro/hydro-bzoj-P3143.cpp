#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<pair<int,int>> edges(m);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        edges[i] = {u, v};
        deg[u]++; deg[v]++;
    }
    int sz = n - 1;
    vector<vector<double>> A(sz, vector<double>(sz + 1, 0.0));
    for (int i = 1; i <= sz; i++) {
        A[i - 1][i - 1] = 1.0;
        if (i == 1) A[i - 1][sz] = 1.0;
    }
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        if (u <= sz && v <= sz) {
            A[u - 1][v - 1] -= 1.0 / deg[v];
            A[v - 1][u - 1] -= 1.0 / deg[u];
        }
    }
    // Gaussian elimination with partial pivoting
    for (int col = 0; col < sz; col++) {
        int piv = col;
        for (int r = col + 1; r < sz; r++)
            if (fabs(A[r][col]) > fabs(A[piv][col])) piv = r;
        if (piv != col) swap(A[col], A[piv]);
        double dv = A[col][col];
        if (fabs(dv) < 1e-15) continue;
        for (int r = col + 1; r < sz; r++) {
            double f = A[r][col] / dv;
            if (f == 0.0) continue;
            for (int c = col; c <= sz; c++) A[r][c] -= f * A[col][c];
        }
    }
    vector<double> x(sz, 0.0);
    for (int i = sz - 1; i >= 0; i--) {
        double s = A[i][sz];
        for (int j = i + 1; j < sz; j++) s -= A[i][j] * x[j];
        x[i] = s / A[i][i];
    }
    vector<double> fx(n + 1, 0.0);
    for (int i = 1; i <= sz; i++) fx[i] = x[i - 1];
    vector<double> f(m);
    for (int i = 0; i < m; i++) {
        int u = edges[i].first, v = edges[i].second;
        f[i] = fx[u] / deg[u] + fx[v] / deg[v];
    }
    sort(f.begin(), f.end(), greater<double>());
    double ans = 0.0;
    for (int i = 0; i < m; i++) ans += f[i] * (i + 1);
    cout << fixed << setprecision(3) << ans << "\n";
    return 0;
}
