#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, v, e;
    if (!(cin >> n >> m >> v >> e)) return 0;

    vector<int> c(n + 1), d(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];
    for (int i = 1; i <= n; ++i) cin >> d[i];

    vector<double> p(n + 1, 0.0);
    for (int i = 1; i <= n; ++i) cin >> p[i];

    const int INF_DIST = 1000000000;
    vector<vector<int>> dist(v + 1, vector<int>(v + 1, INF_DIST));
    for (int i = 1; i <= v; ++i) dist[i][i] = 0;

    for (int i = 0; i < e; ++i) {
        int a, b, w;
        cin >> a >> b >> w;
        if (w < dist[a][b]) {
            dist[a][b] = w;
            dist[b][a] = w;
        }
    }

    for (int k = 1; k <= v; ++k) {
        for (int i = 1; i <= v; ++i) {
            if (dist[i][k] == INF_DIST) continue;
            for (int j = 1; j <= v; ++j) {
                if (dist[k][j] == INF_DIST) continue;
                int nd = dist[i][k] + dist[k][j];
                if (nd < dist[i][j]) dist[i][j] = nd;
            }
        }
    }

    m = min(m, n);
    const double INF = 1e100;

    vector<array<double, 2>> prev(m + 1), cur(m + 1);
    for (int j = 0; j <= m; ++j) {
        prev[j][0] = prev[j][1] = INF;
    }

    // The first period has no travel cost.
    prev[0][0] = 0.0;
    if (m >= 1) prev[1][1] = 0.0;

    for (int i = 2; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            cur[j][0] = cur[j][1] = INF;
        }

        int lim = min(i, m);
        for (int j = 0; j <= lim; ++j) {
            double best0 = INF;
            if (prev[j][0] < INF) {
                best0 = min(best0,
                    prev[j][0] + dist[c[i - 1]][c[i]]);
            }
            if (prev[j][1] < INF) {
                best0 = min(best0,
                    prev[j][1]
                    + p[i - 1] * dist[d[i - 1]][c[i]]
                    + (1.0 - p[i - 1]) * dist[c[i - 1]][c[i]]);
            }
            cur[j][0] = best0;

            if (j >= 1) {
                double best1 = INF;
                if (prev[j - 1][0] < INF) {
                    best1 = min(best1,
                        prev[j - 1][0]
                        + p[i] * dist[c[i - 1]][d[i]]
                        + (1.0 - p[i]) * dist[c[i - 1]][c[i]]);
                }
                if (prev[j - 1][1] < INF) {
                    best1 = min(best1,
                        prev[j - 1][1]
                        + p[i - 1] * p[i] * dist[d[i - 1]][d[i]]
                        + p[i - 1] * (1.0 - p[i]) * dist[d[i - 1]][c[i]]
                        + (1.0 - p[i - 1]) * p[i] * dist[c[i - 1]][d[i]]
                        + (1.0 - p[i - 1]) * (1.0 - p[i]) * dist[c[i - 1]][c[i]]);
                }
                cur[j][1] = best1;
            }
        }

        prev.swap(cur);
    }

    double answer = INF;
    for (int j = 0; j <= m; ++j) {
        answer = min(answer, min(prev[j][0], prev[j][1]));
    }

    cout << fixed << setprecision(2) << answer << '\n';
    return 0;
}
