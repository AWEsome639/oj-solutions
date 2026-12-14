#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1505;
const int INF = 1e9;

int n, m;
int a1, b1, a2, b2;
struct Edge { int u, v, w; };
vector<Edge> edges;
vector<pair<int, int>> g[MAXN];
int d[4][MAXN];
bool vis[MAXN];

void dijkstra(int s, int *dist) {
    for (int i = 0; i <= n; i++) dist[i] = INF;
    memset(vis, 0, sizeof(vis));
    dist[s] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, s});
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i].first, w = g[u][i].second;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
}

bool onShort(int a, int b, int w, int *da, int *db, int D) {
    return da[a] + w + db[b] == D || da[b] + w + db[a] == D;
}

int main() {
    scanf("%d %d", &n, &m);
    scanf("%d %d %d %d", &a1, &b1, &a2, &b2);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        edges.push_back({u, v, w});
    }
    dijkstra(a1, d[0]);
    dijkstra(b1, d[1]);
    dijkstra(a2, d[2]);
    dijkstra(b2, d[3]);
    int D1 = d[0][b1], D2 = d[2][b2];

    vector<pair<int, int>> dag[MAXN];
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (!onShort(u, v, w, d[0], d[1], D1)) continue;
        if (!onShort(u, v, w, d[2], d[3], D2)) continue;
        if (d[0][u] + w == d[0][v]) dag[u].push_back({v, w});
        else if (d[0][v] + w == d[0][u]) dag[v].push_back({u, w});
    }

    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i + 1;
    sort(ord.begin(), ord.end(), [](int x, int y) { return d[0][x] < d[0][y]; });

    vector<int> dp(n + 1, 0);
    int ans = 0;
    for (size_t i = 0; i < ord.size(); i++) {
        int u = ord[i];
        for (size_t j = 0; j < dag[u].size(); j++) {
            int v = dag[u][j].first, w = dag[u][j].second;
            dp[v] = max(dp[v], dp[u] + w);
            ans = max(ans, dp[v]);
        }
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(m log n), Memory: O(n + m)
