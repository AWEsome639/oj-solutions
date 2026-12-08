// luogu P2185 公路通行税：图的直径（最远两城市的最少路径边数）× 100
#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2) {
        if (n == 0 && m == 0) break;
        std::vector<std::vector<int> > g(static_cast<size_t>(n) + 1);
        for (int i = 0; i < m; ++i) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) { a = b = 0; break; }
            if (a < 1 || a > n || b < 1 || b > n) continue;
            g[a].push_back(b);
            g[b].push_back(a);
        }
        int diam = 0;
        std::vector<int> dist(static_cast<size_t>(n) + 1, -1);
        std::queue<int> q;
        for (int s = 1; s <= n; ++s) {
            std::fill(dist.begin(), dist.end(), -1);
            dist[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                if (dist[u] > diam) diam = dist[u];
                for (size_t k = 0; k < g[u].size(); ++k) {
                    int v = g[u][k];
                    if (dist[v] < 0) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }
        }
        printf("%d\n", diam * 100);
    }
    return 0;
}
