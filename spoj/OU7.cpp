#include <bits/stdc++.h>
using namespace std;
int n;
int adjm[12];
int color_[12];
bool canColor(int k, int used) {
    if (used == n) return true;
    // choose uncolored vertex with maximum saturation (number distinct neighbor colors), tie max degree
    int best = -1, bestSat = -1, bestDeg = -1;
    for (int v = 0; v < n; ++v) {
        if (color_[v] != -1) continue;
        int mask = 0;
        for (int u = 0; u < n; ++u) if ((adjm[v] >> u) & 1) if (color_[u] >= 0) mask |= 1 << color_[u];
        int sat = __builtin_popcount((unsigned)mask);
        int deg = __builtin_popcount((unsigned)adjm[v]);
        if (sat > bestSat || (sat == bestSat && deg > bestDeg)) { bestSat = sat; bestDeg = deg; best = v; }
    }
    int ban = 0;
    for (int u = 0; u < n; ++u) if ((adjm[best] >> u) & 1) if (color_[u] >= 0) ban |= 1 << color_[u];
    for (int c = 0; c < k; ++c) {
        if (ban & (1 << c)) continue;
        color_[best] = c;
        if (canColor(k, used + 1)) return true;
        color_[best] = -1;
    }
    return false;
}
int chromatic() {
    for (int k = 1; k <= n; ++k) {
        for (int i = 0; i < n; ++i) color_[i] = -1;
        if (canColor(k, 0)) return k;
    }
    return n;
}
int main() {
    int tc = 0;
    while (cin >> n && n != 0) {
        ++tc;
        vector<long double> x(n), y(n);
        for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
        for (int i = 0; i < n; ++i) adjm[i] = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                long double dx = x[i] - x[j], dy = y[i] - y[j];
                long double d2 = dx * dx + dy * dy;
                if (d2 <= 400.0L + 1e-12L) {
                    adjm[i] |= 1 << j;
                    adjm[j] |= 1 << i;
                }
            }
        int f = chromatic();
        cout << "The towers in case " << tc << " can be covered in " << f << " frequencies.\n";
    }
    return 0;
}
