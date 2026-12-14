#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<vector<int>> G(m, vector<int>(n, -1));
    vector<int> deg(m, 0);
    vector<double> B(m, 0);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> G[i][j];
            if (G[i][j] != -1) { deg[i]++; B[i] += G[i][j]; }
        }
    }
    vector<int> c(n, 0);
    vector<double> A(n, 0), C(n, 0);
    vector<vector<int>> E(n, vector<int>(n, 0));
    vector<vector<int>> S(n);
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < m; i++) {
            if (G[i][j] != -1) {
                S[j].push_back(i);
                c[j]++;
                A[j] += G[i][j];
                C[j] += B[i];
            }
        }
    }
    for (int j = 0; j < n; j++) {
        for (int i : S[j]) {
            for (int k = 0; k < n; k++) {
                if (G[i][k] != -1) E[j][k]++;
            }
        }
    }
    vector<double> T(n, 0);
    for (int j = 0; j < n; j++) {
        for (int i : S[j]) T[j] += deg[i];
    }

    vector<vector<double>> M(n, vector<double>(n+1, 0.0));
    for (int j = 0; j < n; j++) {
        for (int k = 0; k < n; k++) {
            M[j][k] = -E[j][k] / T[j];
        }
        M[j][j] += 1.0;
        M[j][n] = C[j]/T[j] - A[j]/c[j];
    }

    vector<int> where(n, -1);
    int row = 0;
    for (int col = 0; col < n; col++) {
        int sel = row;
        for (int r = row+1; r < n; r++)
            if (fabs(M[r][col]) > fabs(M[sel][col])) sel = r;
        if (fabs(M[sel][col]) < 1e-9) continue;
        swap(M[sel], M[row]);
        where[col] = row;
        double piv = M[row][col];
        for (int k = col; k <= n; k++) M[row][k] /= piv;
        for (int r = 0; r < n; r++) {
            if (r != row) {
                double f = M[r][col];
                if (fabs(f) > 0) {
                    for (int k = col; k <= n; k++) M[r][k] -= f * M[row][k];
                }
            }
        }
        row++;
    }
    for (int r = 0; r < n; r++) {
        bool allZero = true;
        for (int k = 0; k < n; k++) if (fabs(M[r][k]) > 1e-9) { allZero = false; break; }
        if (allZero && fabs(M[r][n]) > 1e-7) {
            cout << "fail\n";
            return 0;
        }
    }

    vector<double> d(n, 0.0);
    for (int k = 0; k < n; k++) if (where[k] != -1) d[k] = M[where[k]][n];

    vector<double> avg(m, 0.0);
    for (int i = 0; i < m; i++) {
        double sum = 0;
        for (int k = 0; k < n; k++) if (G[i][k] != -1) sum += G[i][k] + d[k];
        avg[i] = sum / deg[i];
    }
    vector<int> ord(m);
    iota(ord.begin(), ord.end(), 0);
    auto key = [&](int i) { return floor(avg[i]*1000.0 + 0.5) / 1000.0; };
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        double ka = key(a), kb = key(b);
        if (fabs(ka-kb) > 1e-12) return ka > kb;
        return a < b;
    });
    for (int i : ord) cout << i+1 << "\n";
    return 0;
}
// Time: O(n^3 + m n), Memory: O(n^2 + m n)
