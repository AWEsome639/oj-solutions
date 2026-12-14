#include <bits/stdc++.h>
using namespace std;

int N;
double EU;
vector<double> s, k, vp;

// solve speed for one segment given Lagrange multiplier lambda
double speed(int i, double lambda) {
    double kk = k[i], w = vp[i];
    double lo = max(w, 0.0);
    if (lo < 1e-12) lo = 1e-12;
    double hi = lo + 1.0;
    // g(v) = 2*lambda*k*v^2*(v-w) - 1
    auto g = [&](double v) { return 2.0 * lambda * kk * v * v * (v - w) - 1.0; };
    if (lambda < 1e-15) return 1e9;
    while (g(hi) < 0) hi *= 2.0;
    for (int it = 0; it < 80; ++it) {
        double mid = (lo + hi) / 2.0;
        if (g(mid) < 0) lo = mid; else hi = mid;
    }
    return (lo + hi) / 2.0;
}

pair<double,double> evaluate(double lambda) {
    double time = 0, energy = 0;
    for (int i = 0; i < N; ++i) {
        double v = speed(i, lambda);
        time += s[i] / v;
        energy += k[i] * s[i] * (v - vp[i]) * (v - vp[i]);
    }
    return {time, energy};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> EU;
    s.resize(N); k.resize(N); vp.resize(N);
    for (int i = 0; i < N; ++i) cin >> s[i] >> k[i] >> vp[i];

    double lo = 0.0, hi = 1e10;
    // energy decreases as lambda grows
    for (int it = 0; it < 100; ++it) {
        double mid = (lo + hi) / 2.0;
        auto pr = evaluate(mid);
        if (pr.second > EU) lo = mid; else hi = mid;
    }
    auto pr = evaluate(hi);
    cout << fixed << setprecision(8) << pr.first << "\n";
    return 0;
}
// Time: O(N log(precision)^2), Memory: O(N)
