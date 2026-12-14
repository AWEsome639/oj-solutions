#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    int px, py;
    char piece;
    cin >> px >> py >> piece;
    int T;
    cin >> T;
    vector<int> cities(T);
    for (int i = 0; i < T; i++) {
        int w, z;
        cin >> w >> z;
        cities[i] = (w - 1) * M + (z - 1);
    }
    int V = N * M;
    auto idx = [&](int x, int y) { return (x - 1) * M + (y - 1); };
    int palace = idx(px, py);
    vector<int> cost(V, 1);
    cost[palace] = 0;

    vector<vector<int>> adj(V);
    for (int x1 = 1; x1 <= N; x1++)
      for (int y1 = 1; y1 <= M; y1++)
        for (int x2 = 1; x2 <= N; x2++)
          for (int y2 = 1; y2 <= M; y2++) {
            int u = idx(x1, y1), v = idx(x2, y2);
            if (u == v) continue;
            bool ok = false;
            if (piece == 'R') ok = (x1 == x2 || y1 == y2);
            else if (piece == 'Q') ok = (x1 == x2 || y1 == y2 || abs(x1 - x2) == abs(y1 - y2));
            else if (piece == 'B') ok = (abs(x1 - x2) == abs(y1 - y2));
            else if (piece == 'N') {
                int dx = abs(x1 - x2), dy = abs(y1 - y2);
                ok = (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
            }
            else if (piece == 'K') ok = (abs(x1 - x2) <= 1 && abs(y1 - y2) <= 1);
            if (ok) adj[u].push_back(v);
        }

    int TT = T + 1;
    int full = (1 << TT) - 1;
    const int INF = 1e9;
    vector<vector<int>> dp(1 << TT, vector<int>(V, INF));
    for (int i = 0; i < T; i++) dp[1 << i][cities[i]] = cost[cities[i]];
    dp[1 << T][palace] = 0;

    for (int mask = 1; mask <= full; mask++) {
        for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
            int oth = mask ^ sub;
            if (sub > oth) continue;
            for (int v = 0; v < V; v++)
                if (dp[sub][v] < INF && dp[oth][v] < INF)
                    dp[mask][v] = min(dp[mask][v], dp[sub][v] + dp[oth][v] - cost[v]);
        }
        queue<int> q;
        vector<bool> inq(V, false);
        for (int v = 0; v < V; v++) if (dp[mask][v] < INF) { q.push(v); inq[v] = true; }
        while (!q.empty()) {
            int v = q.front(); q.pop(); inq[v] = false;
            for (int u : adj[v]) {
                if (dp[mask][u] > dp[mask][v] + cost[u]) {
                    dp[mask][u] = dp[mask][v] + cost[u];
                    if (!inq[u]) { q.push(u); inq[u] = true; }
                }
            }
        }
    }
    int ans = INF;
    for (int v = 0; v < V; v++) ans = min(ans, dp[full][v]);
    cout << (ans >= INF ? -1 : ans) << "\n";
    return 0;
}
// Time: O(3^T V + 2^T (V+E)), Memory: O(2^T V)
