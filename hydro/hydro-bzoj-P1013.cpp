#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<double>> p(n + 1, vector<double>(n));
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> p[i][j];
        }
    }

    vector<vector<double>> A(n, vector<double>(n));
    vector<double> b(n);

    for (int i = 1; i <= n; ++i) {
        double sum1 = 0.0, sum0 = 0.0;
        for (int j = 0; j < n; ++j) {
            A[i - 1][j] = 2.0 * (p[i][j] - p[0][j]);
            sum1 += p[i][j] * p[i][j];
            sum0 += p[0][j] * p[0][j];
        }
        b[i - 1] = sum1 - sum0;
    }

    // Gaussian elimination with partial pivoting
    const double EPS = 1e-9;
    for (int col = 0; col < n; ++col) {
        int pivot = col;
        for (int row = col + 1; row < n; ++row) {
            if (fabs(A[row][col]) > fabs(A[pivot][col])) {
                pivot = row;
            }
        }
        if (fabs(A[pivot][col]) < EPS) continue;
        if (pivot != col) {
            swap(A[pivot], A[col]);
            swap(b[pivot], b[col]);
        }
        double div = A[col][col];
        for (int j = col; j < n; ++j) A[col][j] /= div;
        b[col] /= div;
        for (int row = 0; row < n; ++row) {
            if (row != col && fabs(A[row][col]) > EPS) {
                double factor = A[row][col];
                for (int j = col; j < n; ++j) {
                    A[row][j] -= factor * A[col][j];
                }
                b[row] -= factor * b[col];
            }
        }
    }

    cout << fixed << setprecision(3);
    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << b[i];
    }
    cout << '\n';

    return 0;
}
