#include <bits/stdc++.h>
using namespace std;

int n;
double x[305], y[305];
double m[305], c[305];

double profile(double xx) {
    for (int i = 1; i < n; i++) {
        if (xx <= x[i + 1] + 1e-9) {
            return y[i] + m[i] * (xx - x[i]);
        }
    }
    return y[n];
}

double top(double xx) {
    double res = -1e18;
    for (int i = 1; i < n; i++) {
        res = max(res, m[i] * xx + c[i]);
    }
    return res;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%lf", &x[i]);
    for (int i = 1; i <= n; i++) scanf("%lf", &y[i]);
    for (int i = 1; i < n; i++) {
        m[i] = (y[i + 1] - y[i]) / (x[i + 1] - x[i]);
        c[i] = y[i] - m[i] * x[i];
    }
    vector<double> cand;
    for (int i = 1; i <= n; i++) cand.push_back(x[i]);
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (fabs(m[i] - m[j]) > 1e-12) {
                double xx = (c[j] - c[i]) / (m[i] - m[j]);
                if (xx >= x[1] - 1e-9 && xx <= x[n] + 1e-9) cand.push_back(xx);
            }
        }
    }
    double ans = 1e18;
    for (size_t k = 0; k < cand.size(); k++) {
        double xx = cand[k];
        ans = min(ans, top(xx) - profile(xx));
    }
    printf("%.3f\n", ans);
    return 0;
}
// Time: O(n^3), Memory: O(n)
