#include <bits/stdc++.h>
using namespace std;

// Maximize profit / duration over all closed walks.
// Decompose a cycle into "holding" legs (buy at i, sell at k) and empty
// walks. For a candidate lambda, an optimal cycle exists iff the graph whose
// edge weight is profit - lambda * time contains a positive cycle.
// Binary search the optimum ratio, then floor it.

typedef long long ll;

const ll INF = (ll)4e18;

int N, M, K;
ll T[105][105];
ll bestTrade[105][105];

// returns true iff there exists a cycle with weight > 0
bool check(double lambda) {
    vector<double> dist(N + 1, 0.0);
    for (int round = 1; round <= N; ++round) {
        bool changed = false;
        for (int i = 1; i <= N; ++i) {
            for (int k = 1; k <= N; ++k) {
                if (i == k || T[i][k] >= INF) continue;
                double w = -lambda * (double)T[i][k];
                if (dist[k] < dist[i] + w) {
                    dist[k] = dist[i] + w;
                    changed = true;
                }
                if (bestTrade[i][k] > -INF) {
                    double w2 = (double)bestTrade[i][k] - lambda * (double)T[i][k];
                    if (dist[k] < dist[i] + w2) {
                        dist[k] = dist[i] + w2;
                        changed = true;
                    }
                }
            }
        }
        if (!changed) break;
    }
    for (int i = 1; i <= N; ++i) {
        for (int k = 1; k <= N; ++k) {
            if (i == k || T[i][k] >= INF) continue;
            double w = -lambda * (double)T[i][k];
            if (dist[k] < dist[i] + w - 1e-12) return true;
            if (bestTrade[i][k] > -INF) {
                double w2 = (double)bestTrade[i][k] - lambda * (double)T[i][k];
                if (dist[k] < dist[i] + w2 - 1e-12) return true;
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> M >> K;
    vector<vector<ll>> buy(N + 1, vector<ll>(K + 1, -1));
    vector<vector<ll>> sell(N + 1, vector<ll>(K + 1, -1));

    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= K; ++j) {
            cin >> buy[i][j] >> sell[i][j];
        }
    }

    for (int i = 1; i <= N; ++i) {
        for (int k = 1; k <= N; ++k) T[i][k] = INF;
        T[i][i] = 0;
    }
    for (int i = 0; i < M; ++i) {
        int u, v; ll t;
        cin >> u >> v >> t;
        T[u][v] = min(T[u][v], t);
    }

    // Floyd-Warshall shortest travel times
    for (int mid = 1; mid <= N; ++mid)
        for (int i = 1; i <= N; ++i)
            for (int k = 1; k <= N; ++k)
                if (T[i][mid] < INF && T[mid][k] < INF)
                    T[i][k] = min(T[i][k], T[i][mid] + T[mid][k]);

    for (int i = 1; i <= N; ++i)
        for (int k = 1; k <= N; ++k) {
            bestTrade[i][k] = -INF;
            for (int j = 1; j <= K; ++j) {
                if (buy[i][j] != -1 && sell[k][j] != -1) {
                    ll profit = sell[k][j] - buy[i][j];
                    bestTrade[i][k] = max(bestTrade[i][k], profit);
                }
            }
        }

    double lo = 0.0, hi = 1e9;
    for (int it = 0; it < 60; ++it) {
        double mid = (lo + hi) / 2;
        if (check(mid)) lo = mid;
        else hi = mid;
    }
    ll ans = (ll)floor(lo + 1e-9);
    cout << ans << '\n';
    return 0;
}
