// BZOJ P1774 [Usaco2009 Dec] Toll
// Cost of a path s..t = sum of edge tolls + max of vertex tolls on the path
// (vertex tolls of s and t included).  Answer K queries.
//
// Approach: order vertices by vertex toll.  Process them one by one, running
// one Floyd update step with that vertex as the middle point, and remember the
// set S of already processed vertices.  After a step, dist[][] holds shortest
// edge-only distances inside the subgraph induced by S.  A path whose most
// expensive vertex is the one handled at this step lies completely in S, so
// best[s][t] = min over steps of dist[s][t] + C[step] for s,t in S.
//
// Complexity O(N^3 + K).  N <= 250.

#include <cstdio>
#include <algorithm>

typedef long long ll;

const int MAXN = 255;
const ll INF = (ll)4000000000000000000LL;

int n, m, q;
int c[MAXN];
ll dist[MAXN][MAXN];
ll best[MAXN][MAXN];
int ord[MAXN];
bool inS[MAXN];

int main() {
    if (scanf("%d %d %d", &n, &m, &q) != 3) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            dist[i][j] = (i == j) ? 0 : INF;
            best[i][j] = INF;
        }
        inS[i] = false;
    }
    for (int e = 0; e < m; e++) {
        int a, b, l;
        if (scanf("%d %d %d", &a, &b, &l) != 3) return 0;
        if (l < dist[a][b]) {
            dist[a][b] = l;
            dist[b][a] = l;
        }
    }
    for (int i = 1; i <= n; i++) ord[i] = i;
    std::sort(ord + 1, ord + n + 1, [](int x, int y) {
        if (c[x] != c[y]) return c[x] < c[y];
        return x < y;
    });
    for (int step = 1; step <= n; step++) {
        int mid = ord[step];
        for (int i = 1; i <= n; i++) {
            if (dist[i][mid] >= INF) continue;
            ll di = dist[i][mid];
            for (int j = 1; j <= n; j++) {
                if (dist[mid][j] >= INF) continue;
                ll cand = di + dist[mid][j];
                if (cand < dist[i][j]) dist[i][j] = cand;
            }
        }
        inS[mid] = true;
        ll w = c[mid];
        for (int i = 1; i <= n; i++) {
            if (!inS[i]) continue;
            ll *rowD = dist[i];
            ll *rowB = best[i];
            for (int j = 1; j <= n; j++) {
                if (!inS[j]) continue;
                ll cand = rowD[j] + w;
                if (cand < rowB[j]) rowB[j] = cand;
            }
        }
    }
    for (int i = 0; i < q; i++) {
        int s, t;
        if (scanf("%d %d", &s, &t) != 2) return 0;
        printf("%lld\n", best[s][t]);
    }
    return 0;
}
