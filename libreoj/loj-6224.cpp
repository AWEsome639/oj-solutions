#include <bits/stdc++.h>
using namespace std;

struct MCMF {
    struct Edge { int to, cap, cost, rev; };
    int n;
    vector<vector<Edge>> g;
    vector<int> h, dist, prevv, preve;
    MCMF(int n) : n(n), g(n), h(n, 0), dist(n), prevv(n), preve(n) {}
    void addEdge(int u, int v, int cap, int cost) {
        g[u].push_back({v, cap, cost, (int)g[v].size()});
        g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
    }
    pair<int, int> flow(int s, int t, int maxf) {
        int flow = 0, cost = 0;
        while (maxf > 0) {
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
            fill(dist.begin(), dist.end(), INT_MAX);
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top(); pq.pop();
                if (dist[u] < d) continue;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && dist[e.to] > d + e.cost + h[u] - h[e.to]) {
                        dist[e.to] = d + e.cost + h[u] - h[e.to];
                        prevv[e.to] = u; preve[e.to] = i;
                        pq.push({dist[e.to], e.to});
                    }
                }
            }
            if (dist[t] == INT_MAX) break;
            for (int v = 0; v < n; v++) if (dist[v] < INT_MAX) h[v] += dist[v];
            int d = maxf;
            for (int v = t; v != s; v = prevv[v]) d = min(d, g[prevv[v]][preve[v]].cap);
            maxf -= d; flow += d;
            cost += d * h[t];
            for (int v = t; v != s; v = prevv[v]) {
                Edge &e = g[prevv[v]][preve[v]];
                e.cap -= d;
                g[v][e.rev].cap += d;
            }
        }
        return {flow, cost};
    }
};

int main() {
    int a, b;
    scanf("%d %d", &a, &b);
    int P, Q;
    scanf("%d %d", &P, &Q);
    int W = Q + 1, H = P + 1;
    int nV = W * H;
    auto id = [&](int x, int y) { return y * W + x; };

    vector<vector<int>> east(H, vector<int>(Q));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < Q; x++)
            scanf("%d", &east[y][x]);
    vector<vector<int>> north(W, vector<int>(P));
    for (int x = 0; x < W; x++)
        for (int y = 0; y < P; y++)
            scanf("%d", &north[x][y]);

    int S = nV, T = nV + 1;
    MCMF mcmf(nV + 2);
    const int INF = 1e9;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < Q; x++) {
            int u = id(x, y), v = id(x + 1, y);
            mcmf.addEdge(u, v, 1, -east[y][x]);
            mcmf.addEdge(u, v, INF, 0);
        }
    }
    for (int x = 0; x < W; x++) {
        for (int y = 0; y < P; y++) {
            int u = id(x, y), v = id(x, y + 1);
            mcmf.addEdge(u, v, 1, -north[x][y]);
            mcmf.addEdge(u, v, INF, 0);
        }
    }

    int total = 0;
    for (int i = 0; i < a; i++) {
        int k, x, y;
        scanf("%d %d %d", &k, &x, &y);
        mcmf.addEdge(S, id(x, y), k, 0);
        total += k;
    }
    for (int i = 0; i < b; i++) {
        int r, x, y;
        scanf("%d %d %d", &r, &x, &y);
        mcmf.addEdge(id(x, y), T, r, 0);
    }

    auto res = mcmf.flow(S, T, total);
    printf("%d\n", -res.second);
    return 0;
}
// Time: O(F * E log V), Memory: O(V + E)
