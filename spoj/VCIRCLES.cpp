#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<double> x(N), y(N), r(N);
    for (int i = 0; i < N; i++) cin >> x[i] >> y[i] >> r[i];
    const double PI = acos(-1.0);
    const double EPS = 1e-12;
    double area = 0.0;
    for (int i = 0; i < N; i++) {
        bool covered = false;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = x[i] - x[j], dy = y[i] - y[j];
            double d = sqrt(dx*dx + dy*dy);
            if (d + r[i] <= r[j] + 1e-10) {
                if (r[j] > r[i] + 1e-10 || j < i) { covered = true; break; }
            }
        }
        if (covered) continue;
        vector<pair<double,double>> intervals;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = x[j] - x[i], dy = y[j] - y[i];
            double d = sqrt(dx*dx + dy*dy);
            if (d >= r[i] + r[j] - 1e-12) continue;
            if (d + r[j] <= r[i] + 1e-12) continue; // j inside i
            if (d + r[i] <= r[j] + 1e-12) { covered = true; break; } // shouldn't happen
            double base = atan2(dy, dx);
            double val = (d*d + r[i]*r[i] - r[j]*r[j]) / (2.0 * d * r[i]);
            if (val < -1.0) val = -1.0;
            if (val > 1.0) val = 1.0;
            double beta = acos(val);
            double a = base - beta, b = base + beta;
            // normalize to [0, 2pi)
            while (a < 0) { a += 2*PI; b += 2*PI; }
            while (a >= 2*PI) { a -= 2*PI; b -= 2*PI; }
            if (b <= 2*PI) {
                intervals.push_back({a, b});
            } else {
                intervals.push_back({a, 2*PI});
                intervals.push_back({0, b - 2*PI});
            }
        }
        if (covered) continue;
        sort(intervals.begin(), intervals.end());
        vector<pair<double,double>> merged;
        for (auto &iv : intervals) {
            if (merged.empty() || iv.first > merged.back().second + 1e-12) merged.push_back(iv);
            else if (iv.second > merged.back().second) merged.back().second = iv.second;
        }
        // exposed arcs = complement in [0, 2pi]
        vector<pair<double,double>> arcs;
        double cur = 0;
        for (auto &iv : merged) {
            if (iv.first > cur + 1e-12) arcs.push_back({cur, iv.first});
            if (iv.second > cur) cur = iv.second;
        }
        if (cur < 2*PI - 1e-12) arcs.push_back({cur, 2*PI});
        for (auto &a : arcs) {
            double t1 = a.first, t2 = a.second;
            double val = r[i]*x[i]*(sin(t2)-sin(t1)) - r[i]*y[i]*(cos(t2)-cos(t1)) + r[i]*r[i]*(t2-t1);
            area += 0.5 * val;
        }
    }
    cout << fixed << setprecision(5) << area << '\n';
    return 0;
}
