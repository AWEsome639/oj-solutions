#include <bits/stdc++.h>
using namespace std;

static const int ITER = 55;

double eval2(const vector<double>& a, const vector<double>& b, double p, int n) {
    double best = 1e100;
    for (int j = 0; j < n; ++j) {
        double v = p * a[j] + (1.0 - p) * b[j];
        if (v < best) best = v;
    }
    return best;
}

double solve2(const vector<double>& a, const vector<double>& b, int n) {
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < ITER; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        double f1 = eval2(a, b, m1, n);
        double f2 = eval2(a, b, m2, n);
        if (f1 < f2) lo = m1;
        else hi = m2;
    }
    return eval2(a, b, (lo + hi) / 2.0, n);
}

double eval3_inner(const vector<double>& a, const vector<double>& b, const vector<double>& c,
                   double x, int n) {
    double lo = 0.0, hi = 1.0 - x;
    for (int it = 0; it < ITER; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        double best1 = 1e100, best2 = 1e100;
        for (int j = 0; j < n; ++j) {
            double v1 = x * a[j] + m1 * b[j] + (1.0 - x - m1) * c[j];
            double v2 = x * a[j] + m2 * b[j] + (1.0 - x - m2) * c[j];
            if (v1 < best1) best1 = v1;
            if (v2 < best2) best2 = v2;
        }
        if (best1 < best2) lo = m1;
        else hi = m2;
    }
    double y = (lo + hi) / 2.0;
    double best = 1e100;
    for (int j = 0; j < n; ++j) {
        double v = x * a[j] + y * b[j] + (1.0 - x - y) * c[j];
        if (v < best) best = v;
    }
    return best;
}

double solve3(const vector<double>& a, const vector<double>& b, const vector<double>& c, int n) {
    double lo = 0.0, hi = 1.0;
    for (int it = 0; it < ITER; ++it) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;
        double f1 = eval3_inner(a, b, c, m1, n);
        double f2 = eval3_inner(a, b, c, m2, n);
        if (f1 < f2) lo = m1;
        else hi = m2;
    }
    return eval3_inner(a, b, c, (lo + hi) / 2.0, n);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    cout << fixed << setprecision(3);
    while (T--) {
        int m, n;
        cin >> m >> n;
        vector<vector<double>> M(m, vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                cin >> M[i][j];
        double ans;
        if (m == 1) {
            ans = *min_element(M[0].begin(), M[0].end());
        } else if (m == 2) {
            ans = solve2(M[0], M[1], n);
        } else {
            ans = solve3(M[0], M[1], M[2], n);
        }
        cout << ans << "\n";
    }
    return 0;
}
