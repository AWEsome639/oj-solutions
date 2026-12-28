#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    cout << fixed << setprecision(5);
    while (T--) {
        int N;
        double P;
        string L;
        cin >> N >> P >> L;
        vector<string> cur(N), br(N);
        map<string,int> idx;
        for (int i = 0; i < N; ++i) {
            cin >> cur[i] >> br[i];
            idx[cur[i]] = i;
        }
        int S = idx["start"];
        int Tidx = -1;
        if (idx.count(L)) Tidx = idx[L];
        if (Tidx == -1) {
            cout << "Expected number of times label " << L << " is executed is 0.00000\n";
            continue;
        }
        vector<vector<double>> A(N, vector<double>(N, 0.0));
        vector<double> b(N, 0.0);
        for (int i = 0; i < N; ++i) {
            A[i][i] = 1.0;
            if (i == Tidx) b[i] += 1.0;
            if (cur[i] == "end") {
                // nothing else
            } else if (cur[i] == "start") {
                if (i + 1 < N) A[i][i+1] -= 1.0;
            } else {
                int j = idx[br[i]];
                A[i][j] -= P;
                if (i + 1 < N) A[i][i+1] -= (1.0 - P);
            }
        }
        // Gaussian elimination with partial pivoting
        for (int col = 0; col < N; ++col) {
            int piv = col;
            for (int r = col + 1; r < N; ++r) {
                if (fabs(A[r][col]) > fabs(A[piv][col])) piv = r;
            }
            if (fabs(A[piv][col]) < 1e-12) continue;
            swap(A[piv], A[col]);
            swap(b[piv], b[col]);
            for (int r = 0; r < N; ++r) {
                if (r == col) continue;
                double factor = A[r][col] / A[col][col];
                for (int c = col; c < N; ++c) {
                    A[r][c] -= factor * A[col][c];
                }
                b[r] -= factor * b[col];
            }
        }
        vector<double> x(N, 0.0);
        for (int i = 0; i < N; ++i) {
            if (fabs(A[i][i]) > 1e-12) x[i] = b[i] / A[i][i];
        }
        double ans = x[S];
        cout << "Expected number of times label " << L << " is executed is " << ans << "\n";
    }
    return 0;
}
