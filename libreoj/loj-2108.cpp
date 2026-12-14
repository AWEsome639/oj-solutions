#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-8;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; cin >> n >> m;
    vector<vector<double>> v(n, vector<double>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> v[i][j];
    vector<long long> c(n);
    for (int i = 0; i < n; i++) cin >> c[i];
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return c[x] < c[y]; });

    vector<vector<double>> basis(m);
    int cnt = 0;
    long long total = 0;
    for (int idx : ord) {
        vector<double> x = v[idx];
        bool independent = false;
        for (int d = 0; d < m; d++) {
            if (fabs(x[d]) < EPS) continue;
            if (basis[d].empty()) {
                basis[d] = x;
                independent = true;
                break;
            }
            double t = x[d] / basis[d][d];
            for (int j = d; j < m; j++) x[j] -= t * basis[d][j];
        }
        if (independent) { cnt++; total += c[idx]; }
    }
    cout << cnt << " " << total << "\n";
    return 0;
}
// Time: O(n m^2), Memory: O(n m)
