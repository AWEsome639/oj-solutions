#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v; double w; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout << fixed << setprecision(10);
    for (int tc = 0; tc < T; tc++) {
        int n;
        if (!(cin >> n)) break;
        vector<double> px(n), py(n);
        for (int i = 0; i < n; i++) cin >> px[i] >> py[i];
        int V = 2 * n;
        vector<Edge> edges;
        edges.reserve(n * n + 2 * n + 10);
        for (int i = 0; i < n; i++) {
            // 0 <= r_i <= 9999 : -2 r_i <= 0 and 2 r_i <= 19998
            edges.push_back({2 * i, 2 * i + 1, 0.0});
            edges.push_back({2 * i + 1, 2 * i, 19998.0});
            for (int j = i + 1; j < n; j++) {
                double dx = px[i] - px[j], dy = py[i] - py[j];
                double d = sqrt(dx * dx + dy * dy);
                bool consecutive = (j == i + 1) || (i == 0 && j == n - 1);
                if (consecutive) {
                    // r_i + r_j >= d  <=>  -r_i - r_j <= -d
                    edges.push_back({2 * j, 2 * i + 1, -d});
                    edges.push_back({2 * i, 2 * j + 1, -d});
                } else {
                    // r_i + r_j <= d
                    edges.push_back({2 * j + 1, 2 * i, d});
                    edges.push_back({2 * i + 1, 2 * j, d});
                }
            }
        }
        vector<double> y(V, 0.0);
        for (int it = 0; it < 2 * V + 2; it++) {
            bool changed = false;
            for (auto &e : edges) {
                double cand = y[e.u] + e.w;
                if (y[e.v] > cand + 1e-12) {
                    y[e.v] = cand;
                    changed = true;
                }
            }
            if (!changed) break;
        }
        for (int i = 0; i < n; i++) {
            double r = (y[2 * i] - y[2 * i + 1]) / 2.0;
            if (r < 0) r = 0;
            if (r > 9999.0) r = 9999.0;
            cout << r << "\n";
        }
    }
    return 0;
}
