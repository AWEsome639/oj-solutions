#include <bits/stdc++.h>
using namespace std;

/*
 * Gaussian elimination on the augmented matrix (partial pivoting).
 * If some column has no usable pivot, the system is not uniquely solvable.
 */

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<vector<double> > a(n, vector<double>(n + 1));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            int v;
            scanf("%d", &v);
            a[i][j] = (double)v;
        }
    }

    const double EPS = 1e-9;
    int row = 0;

    for (int col = 0; col < n; ++col) {
        int piv = -1;
        double best = 0.0;
        for (int i = row; i < n; ++i) {
            double v = fabs(a[i][col]);
            if (v > best) { best = v; piv = i; }
        }
        if (piv == -1 || best < EPS) {
            printf("No Solution\n");
            return 0;
        }
        swap(a[row], a[piv]);

        double d = a[row][col];
        for (int j = col; j <= n; ++j) a[row][j] /= d;

        for (int i = 0; i < n; ++i) {
            if (i == row) continue;
            double f = a[i][col];
            if (fabs(f) < EPS) {
                a[i][col] = 0.0;
                continue;
            }
            for (int j = col; j <= n; ++j) a[i][j] -= f * a[row][j];
        }
        ++row;
    }

    for (int i = 0; i < n; ++i) {
        double x = a[i][n];
        if (fabs(x) < 1e-9) x = 0.0;  /* keep away from "-0.00" */
        printf("%.2f\n", x);
    }
    return 0;
}
