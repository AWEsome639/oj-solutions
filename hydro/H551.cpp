// bzoj-P1001 [Beijing2006] Catch the Rabbit
// Planar graph min-cut = shortest path in the dual graph.
// Grid nodes (i,j), 1<=i<=n, 1<=j<=m. Each cell (i,j), 1<=i<n, 1<=j<m,
// is split by diagonal (i,j)-(i+1,j+1) into two triangles:
//   down(i,j): (i,j),(i+1,j),(i+1,j+1)
//   up  (i,j): (i,j),(i,j+1),(i+1,j+1)
// Top + right belong to the source-side outer face; left + bottom to the
// sink-side outer face. Dual shortest path S -> T equals the min cut.
#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

static const int INF = 1 << 30;

int n, m;

inline int down(int i, int j) { return 2 * ((i - 1) * (m - 1) + (j - 1)); }
inline int up(int i, int j) { return down(i, j) + 1; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int C = (n - 1) * (m - 1);
    int S = 2 * C, T = S + 1, N = T + 1;
    vector<vector<pair<int, int> > > g(N);

    auto ad = [&](int a, int b, int w) {
        g[a].push_back(make_pair(b, w));
        g[b].push_back(make_pair(a, w));
    };

    // horizontal edges (i,j)-(i,j+1)
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m - 1; ++j) {
            int w; scanf("%d", &w);
            if (i == 1) ad(up(1, j), S, w);
            else if (i == n) ad(down(n - 1, j), T, w);
            else ad(down(i - 1, j), up(i, j), w);
        }
    // vertical edges (i,j)-(i+1,j)
    for (int i = 1; i <= n - 1; ++i)
        for (int j = 1; j <= m; ++j) {
            int w; scanf("%d", &w);
            if (j == 1) ad(down(i, 1), T, w);
            else if (j == m) ad(up(i, m - 1), S, w);
            else ad(up(i, j - 1), down(i, j), w);
        }
    // diagonal edges (i,j)-(i+1,j+1)
    for (int i = 1; i <= n - 1; ++i)
        for (int j = 1; j <= m - 1; ++j) {
            int w; scanf("%d", &w);
            ad(down(i, j), up(i, j), w);
        }

    vector<int> dist(N, INF);
    priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;
    dist[S] = 0;
    pq.push(make_pair(0, S));
    while (!pq.empty()) {
        int du = pq.top().first, u = pq.top().second; pq.pop();
        if (du != dist[u]) continue;
        for (size_t k = 0; k < g[u].size(); ++k) {
            int to = g[u][k].first, w = g[u][k].second;
            if (dist[to] > du + w) {
                dist[to] = du + w;
                pq.push(make_pair(dist[to], to));
            }
        }
    }

    printf("%d\n", dist[T]);
    return 0;
}
