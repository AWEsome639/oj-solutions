#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<long double>> p(n + 1, vector<long double>(n));
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> p[i][j];
        }
    }

    // Build the linear system by subtracting the first sphere equation.
    vector<vector<long double>> a(n, vector<long double>(n + 1, 0.0L));

    for (int i = 0; i < n; ++i) {
        long double sqCur = 0.0L;
        long double sqFirst = 0.0L;

        for (int j = 0; j < n; ++j) {
            sqCur += p[i + 1][j] * p[i + 1][j];
            sqFirst += p[0][j] * p[0][j];
        }

        for (int j = 0; j < n; ++j) {
            a[i][j] = 2.0L * (p[i + 1][j] - p[0][j]);
        }
        a[i][n] = sqCur - sqFirst;
    }

    // Gauss-Jordan elimination with partial pivoting.
    for (int col = 0; col < n; ++col) {
        int pivot = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::fabs(a[row][col]) > std::fabs(a[pivot][col])) {
                pivot = row;
            }
        }

        swap(a[col], a[pivot]);

        long double div = a[col][col];
        for (int j = col; j <= n; ++j) {
            a[col][j] /= div;
        }

        for (int row = 0; row < n; ++row) {
            if (row == col) continue;

            long double factor = a[row][col];
            if (std::fabs(factor) < 1e-18L) continue;

            for (int j = col; j <= n; ++j) {
                a[row][j] -= factor * a[col][j];
            }
        }
    }

    vector<long double> center(n);
    for (int i = 0; i < n; ++i) {
        center[i] = a[i][n];
        if (std::fabs(center[i]) < 1e-7L) {
            center[i] = 0.0L;
        }
    }

    cout << fixed << setprecision(3);
    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << center[i];
    }
    cout << '\n';

    return 0;
}
