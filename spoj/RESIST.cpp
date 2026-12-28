#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    while (cin >> N >> M) {
        vector<vector<double>> G(N, vector<double>(N, 0.0));
        for (int i = 0; i < M; ++i) {
            int a, b, r;
            cin >> a >> b >> r;
            --a; --b;
            double c = 1.0 / r;
            G[a][a] += c;
            G[b][b] += c;
            G[a][b] -= c;
            G[b][a] -= c;
        }
        int n = N - 1;
        vector<vector<double>> A(n, vector<double>(n, 0.0));
        vector<double> b(n, 0.0);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                A[i][j] = G[i][j];
            }
        }
        b[0] = 1.0; // node 1 (index 0)
        // Gaussian elimination with partial pivoting
        for (int col = 0; col < n; ++col) {
            int piv = col;
            double mx = fabs(A[col][col]);
            for (int r = col + 1; r < n; ++r) {
                if (fabs(A[r][col]) > mx) {
                    mx = fabs(A[r][col]);
                    piv = r;
                }
            }
            if (mx < 1e-12) continue;
            if (piv != col) {
                swap(A[piv], A[col]);
                swap(b[piv], b[col]);
            }
            double div = A[col][col];
            for (int j = col; j < n; ++j) A[col][j] /= div;
            b[col] /= div;
            for (int r = 0; r < n; ++r) {
                if (r == col) continue;
                double factor = A[r][col];
                if (fabs(factor) < 1e-12) continue;
                for (int j = col; j < n; ++j) A[r][j] -= factor * A[col][j];
                b[r] -= factor * b[col];
            }
        }
        double ans = b[0];
        cout << fixed << setprecision(2) << ans << "\n";
    }
    return 0;
}
