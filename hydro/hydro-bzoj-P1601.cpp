#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> w(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> w[i];
    }

    vector<vector<long long>> p(n + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cin >> p[i][j];
        }
    }

    // Prim's algorithm on graph with n+1 nodes (0 is virtual source)
    int N = n + 1;
    vector<long long> dist(N, LLONG_MAX);
    vector<bool> used(N, false);
    dist[0] = 0;

    long long ans = 0;

    for (int iter = 0; iter < N; ++iter) {
        int u = -1;
        long long best = LLONG_MAX;
        for (int i = 0; i < N; ++i) {
            if (!used[i] && dist[i] < best) {
                best = dist[i];
                u = i;
            }
        }
        if (u == -1) break;
        used[u] = true;
        ans += dist[u];

        // update distances
        for (int v = 1; v <= n; ++v) {
            if (!used[v]) {
                long long cost;
                if (u == 0) {
                    cost = w[v];
                } else if (v == 0) {
                    cost = w[u];
                } else {
                    cost = p[u][v];
                }
                if (cost < dist[v]) {
                    dist[v] = cost;
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
