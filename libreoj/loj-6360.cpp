#include <bits/stdc++.h>
using namespace std;

int m;
vector<vector<double>> P;
vector<int> pts;
vector<double> center;
double r2;

bool solveLinear(vector<vector<double>> A, vector<double> b, vector<double>& x) {
    int n = m;
    for (int col = 0; col < n; ++col) {
        int piv = col;
        for (int r = col; r < n; ++r) {
            if (fabs(A[r][col]) > fabs(A[piv][col])) piv = r;
        }
        swap(A[col], A[piv]);
        swap(b[col], b[piv]);
        if (fabs(A[col][col]) < 1e-12) return false;
        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            double f = A[r][col] / A[col][col];
            for (int c = col; c < n; ++c) A[r][c] -= f * A[col][c];
            b[r] -= f * b[col];
        }
    }
    x.assign(n, 0);
    for (int i = 0; i < n; ++i) x[i] = b[i] / A[i][i];
    return true;
}

void ballFromR(const vector<int>& R) {
    if (R.empty()) {
        center.assign(m, 0.0);
        r2 = 0.0;
        return;
    }
    if (R.size() == 1) {
        center = P[R[0]];
        r2 = 0.0;
        return;
    }
    vector<double> c(m, 0.0);
    for (int idx : R) {
        for (int d = 0; d < m; ++d) c[d] += P[idx][d];
    }
    for (int d = 0; d < m; ++d) c[d] /= (double)R.size();
    vector<vector<double>> A(m, vector<double>(m, 0.0));
    vector<double> b(m, 0.0);
    int eq = 0;
    for (int i = 1; i < (int)R.size(); ++i) {
        if (eq >= m) break;
        for (int d = 0; d < m; ++d) A[eq][d] = 2.0 * (P[R[i]][d] - P[R[0]][d]);
        double n0 = 0, n1 = 0;
        for (int d = 0; d < m; ++d) {
            n0 += P[R[0]][d] * P[R[0]][d];
            n1 += P[R[i]][d] * P[R[i]][d];
        }
        b[eq] = n1 - n0;
        ++eq;
    }
    vector<double> x;
    if (solveLinear(A, b, x)) {
        bool ok = true;
        for (int d = 0; d < m; ++d) if (!isfinite(x[d])) ok = false;
        if (ok) c = x;
    }
    center = c;
    r2 = 0.0;
    for (int idx : R) {
        double dd = 0;
        for (int d = 0; d < m; ++d) dd += (center[d] - P[idx][d]) * (center[d] - P[idx][d]);
        r2 = max(r2, dd);
    }
}

bool inside(int p) {
    double dd = 0;
    for (int d = 0; d < m; ++d) dd += (center[d] - P[p][d]) * (center[d] - P[p][d]);
    return dd <= r2 + 1e-9;
}

void welzl(int lo, int hi, vector<int>& R) {
    if (lo == hi || (int)R.size() == m + 1) {
        ballFromR(R);
        return;
    }
    int p = pts[hi - 1];
    welzl(lo, hi - 1, R);
    if (inside(p)) return;
    R.push_back(p);
    welzl(lo, hi - 1, R);
    R.pop_back();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n >> m;
    P.resize(n, vector<double>(m));
    for (int i = 0; i < n; ++i) {
        for (int d = 0; d < m; ++d) cin >> P[i][d];
    }
    pts.resize(n);
    iota(pts.begin(), pts.end(), 0);
    mt19937 rng(123456789u);
    shuffle(pts.begin(), pts.end(), rng);
    vector<int> R;
    welzl(0, n, R);
    cout << fixed << setprecision(6);
    for (int d = 0; d < m; ++d) {
        if (d) cout << " ";
        cout << center[d];
    }
    cout << "\n";
    return 0;
}
// Time: O(n 2^m), Memory: O(nm)
