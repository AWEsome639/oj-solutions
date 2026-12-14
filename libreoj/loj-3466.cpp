#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    double h;
    scanf("%d %lf", &n, &h);
    vector<double> x(n), y(n);
    for (int i = 0; i < n; i++) scanf("%lf %lf", &x[i], &y[i]);
    vector<pair<double,double>> seg;
    for (int i = 2; i + 1 < n; i += 2) {
        // i is a valley (odd index 0-based => even in 1-based)
        double xl = x[i-1], yl = y[i-1];
        double xr = x[i+1], yr = y[i+1];
        double tL = (h - y[i]) / (yl - y[i]);
        double xL = x[i] + (xl - x[i]) * tL;
        double tR = (h - y[i]) / (yr - y[i]);
        double xR = x[i] + (xr - x[i]) * tR;
        seg.push_back({min(xL, xR), max(xL, xR)});
    }
    sort(seg.begin(), seg.end(), [](const pair<double,double> &a, const pair<double,double> &b) {
        return a.second < b.second;
    });
    int ans = 0;
    double last = -1e18;
    for (auto &s : seg) {
        if (s.first > last + 1e-9) {
            ans++;
            last = s.second;
        }
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
