#include <bits/stdc++.h>
using namespace std;

struct Circle { double x, y, r; };

int n;
vector<Circle> c;
vector<vector<int>> ch;
vector<double> w;
vector<int> depth;

double dp(int i, int p) {
    int d = depth[i];
    double best = -1e18;
    for (int col = 0; col < 2; ++col) {
        int dA = (p + col) & 1;
        int dB = (d - dA) & 1;
        double own = (dA + dB) * w[i];
        double cur = own;
        for (int j : ch[i]) cur += dp(j, dA);
        best = max(best, cur);
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    c.resize(n);
    for (int i = 0; i < n; ++i) cin >> c[i].x >> c[i].y >> c[i].r;

    vector<int> par(n, -1);
    for (int i = 0; i < n; ++i) {
        double bestR = 1e18;
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            double dx = c[i].x - c[j].x, dy = c[i].y - c[j].y;
            double dist = sqrt(dx*dx + dy*dy);
            if (dist + c[i].r <= c[j].r + 1e-9) {
                if (c[j].r < bestR) { bestR = c[j].r; par[i] = j; }
            }
        }
    }

    ch.resize(n);
    for (int i = 0; i < n; ++i) if (par[i] != -1) ch[par[i]].push_back(i);

    w.resize(n, 0);
    for (int i = 0; i < n; ++i) {
        double childSum = 0;
        for (int j : ch[i]) childSum += c[j].r * c[j].r;
        w[i] = c[i].r * c[i].r - childSum;
    }

    depth.assign(n, 1);
    queue<int> q;
    for (int i = 0; i < n; ++i) if (par[i] == -1) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : ch[u]) {
            depth[v] = depth[u] + 1;
            q.push(v);
        }
    }

    double ans = 0;
    for (int i = 0; i < n; ++i) if (par[i] == -1) ans += dp(i, 0);

    const double PI = acos(-1.0);
    cout << fixed << setprecision(8) << ans * PI << '\n';
    return 0;
}
// Time: O(n^2), Memory: O(n)
