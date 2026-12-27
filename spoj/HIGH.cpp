#include <bits/stdc++.h>
using namespace std;

// Exact integer determinant of a square integer matrix using the
// fraction-free (Bareiss) elimination.  Returns 0 if singular.
static long long detBareiss(vector<vector<long long> > a)
{
    int n = (int)a.size();
    if (n == 0) return 1;              // determinant of empty matrix is 1
    __int128 prev = 1;
    int sign = 1;
    for (int i = 0; i + 1 < n; ++i) {
        if (a[i][i] == 0) {
            int r = -1;
            for (int j = i + 1; j < n; ++j) {
                if (a[j][i] != 0) { r = j; break; }
            }
            if (r < 0) return 0;       // whole column is zero -> singular
            swap(a[i], a[r]);
            sign = -sign;
        }
        __int128 piv = a[i][i];
        for (int j = i + 1; j < n; ++j) {
            for (int k = i + 1; k < n; ++k) {
                // division here is always exact in Bareiss elimination
                __int128 val = (__int128)a[j][k] * piv - (__int128)a[j][i] * a[i][k];
                val /= prev;
                a[j][k] = (long long)val;
            }
            a[j][i] = 0;
        }
        prev = piv;
    }
    __int128 result = (__int128)sign * a[n - 1][n - 1];
    return (long long)result;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t-- > 0) {
        int n, m;
        if (!(cin >> n >> m)) break;

        // Laplacian matrix of the graph (multi-edges counted, self loops ignored)
        vector<vector<long long> > L(n, vector<long long>(n, 0));
        for (int e = 0; e < m; ++e) {
            int a, b;
            if (!(cin >> a >> b)) { a = b = 1; }
            --a; --b;
            if (a == b) continue;                 // no self loops
            if (a < 0 || a >= n || b < 0 || b >= n) continue;
            L[a][a] += 1;
            L[b][b] += 1;
            L[a][b] -= 1;
            L[b][a] -= 1;
        }

        // Kirchhoff (Matrix-Tree) theorem: delete last row and column
        vector<vector<long long> > M(n - 1, vector<long long>(n - 1, 0));
        for (int i = 0; i + 1 < n; ++i)
            for (int j = 0; j + 1 < n; ++j)
                M[i][j] = L[i][j];

        cout << detBareiss(M) << "\n";
    }
    return 0;
}
