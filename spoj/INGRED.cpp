#include <bits/stdc++.h>
using namespace std;

// Floyd-Warshall for all-pairs shortest paths
const int INF = 1e9;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; ++i) dist[i][i] = 0;
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        dist[a][b] = min(dist[a][b], c);
        dist[b][a] = min(dist[b][a], c);
    }
    // Floyd-Warshall
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    int s;
    cin >> s;
    vector<int> stores(s);
    for (int i = 0; i < s; ++i) cin >> stores[i];
    int start1, start2;
    cin >> start1 >> start2;

    // dp1[mask][u]: min cost for kid1 to collect mask of stores, ending at stores[u]
    // dp2[mask][u]: min cost for kid2 to collect mask of stores, ending at stores[u]
    int S = 1 << s;
    vector<vector<int>> dp1(S, vector<int>(s, INF));
    vector<vector<int>> dp2(S, vector<int>(s, INF));

    // Initialize: from start1/start2 to each store
    for (int i = 0; i < s; ++i) {
        if (dist[start1][stores[i]] < INF)
            dp1[1 << i][i] = dist[start1][stores[i]];
        if (dist[start2][stores[i]] < INF)
            dp2[1 << i][i] = dist[start2][stores[i]];
    }

    // DP for kid1
    for (int mask = 1; mask < S; ++mask) {
        for (int u = 0; u < s; ++u) {
            if (!(mask & (1 << u))) continue;
            for (int v = 0; v < s; ++v) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                if (dist[stores[u]][stores[v]] < INF && dp1[mask][u] < INF)
                    dp1[nmask][v] = min(dp1[nmask][v], dp1[mask][u] + dist[stores[u]][stores[v]]);
            }
        }
    }
    // DP for kid2
    for (int mask = 1; mask < S; ++mask) {
        for (int u = 0; u < s; ++u) {
            if (!(mask & (1 << u))) continue;
            for (int v = 0; v < s; ++v) {
                if (mask & (1 << v)) continue;
                int nmask = mask | (1 << v);
                if (dist[stores[u]][stores[v]] < INF && dp2[mask][u] < INF)
                    dp2[nmask][v] = min(dp2[nmask][v], dp2[mask][u] + dist[stores[u]][stores[v]]);
            }
        }
    }

    int ans = INF;
    // Partition the set of stores between the two kids
    for (int mask = 0; mask < S; ++mask) {
        int mask1 = mask;
        int mask2 = ((S - 1) ^ mask);
        int best1 = INF, best2 = INF;
        if (mask1 == 0) best1 = 0;
        else {
            for (int u = 0; u < s; ++u)
                if (dp1[mask1][u] < best1)
                    best1 = dp1[mask1][u];
        }
        if (mask2 == 0) best2 = 0;
        else {
            for (int u = 0; u < s; ++u)
                if (dp2[mask2][u] < best2)
                    best2 = dp2[mask2][u];
        }
        if (best1 < INF && best2 < INF)
            ans = min(ans, best1 + best2);
    }
    cout << ans << endl;
    return 0;
}
