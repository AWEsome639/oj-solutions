// LOJ 2077 "JSOI2016" Flight Scheduling
//
// Model
// -----
// A plane flies a sequence of scheduled flights.  Flight i can be followed by
// flight j iff the same plane can land at Y_i, be serviced, reposition to X_j
// (possibly through other airports, servicing at every landing), and be ready
// to take off at X_j no later than D_j.  Every flight is used exactly once, so
// the answer is the minimum number of vertex-disjoint paths covering all M
// flight-vertices in a DAG, i.e. M - (maximum bipartite matching).
//
// Shortest reposition times
// -------------------------
// Let d[a][b] be the minimum time needed to go from "airport a, already
// serviced and ready to take off" to "airport b, serviced and ready to take
// off", servicing at every intermediate landing and at b.  Then
//     d[a][a] = 0
//     d[a][b] = T[a][b] + P[b]              (a != b, direct leg)
// and Floyd's relaxation d[a][b] = min(d[a][b], d[a][k] + d[k][b]) is exactly
// "fly a->k, service at k, then continue from k", because d[a][k] already ends
// with the service at k and d[k][b] starts right after it.  For a == b the
// value 0 is correct: no landing happens, so no extra service is charged.
// (Charging P[b] again when Y_i == X_j was the bug in the previous draft.)
//
// Edge test
// ---------
// Flight i lands at D_i + T[X_i][Y_i], then needs P[Y_i], so it is ready at
// Y_i at time ready_i = D_i + T[X_i][Y_i] + P[Y_i].  Edge i -> j exists iff
//     ready_i + d[Y_i][X_j] <= D_j.
// Only D_i < D_j is kept (a plane cannot depart twice at the same instant),
// which also makes the graph acyclic; i == j is excluded.
//
// Correctness of the path-cover step
// ----------------------------------
// Any fleet schedule splits the flights into plane routes, and each route is a
// path of the DAG, so #planes >= minimum path cover.  Conversely any path
// cover can be flown by one plane per path (all planes exist at time 0 in any
// airport, temporary legs are unrestricted), so #planes <= minimum path cover.
// For a DAG, minimum path cover = M - maximum matching: each matched pair
// joins two paths, and a matching of size k leaves exactly M-k paths.
//
// Complexity: O(N^3 + M^3) time (Floyd + Kuhn), O(N^2 + M^2) memory.
// All real distances are at most (N-1)*1e6 + N*1e6 < 1e9, so INF = 2e9 is
// above every real value and no distance is ever clamped.
#include <cstdio>
#include <cstring>

static const int MAXN = 505;
static const int INF = 2000000000;

int n, m;
int p[MAXN];
int t[MAXN][MAXN];
int d[MAXN][MAXN];
int x[MAXN], y[MAXN], dep[MAXN];
unsigned char can[MAXN][MAXN];
int matchR[MAXN];
unsigned char vis[MAXN];

static bool augment(int u) {
    for (int v = 0; v < m; ++v) {
        if (!can[u][v] || vis[v]) continue;
        vis[v] = 1;
        if (matchR[v] == -1 || augment(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) scanf("%d", &p[i]);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) scanf("%d", &t[i][j]);

    for (int i = 0; i < n; ++i) {
        d[i][i] = 0;
        for (int j = 0; j < n; ++j)
            if (i != j) d[i][j] = t[i][j] + p[j];
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i) {
            if (d[i][k] >= INF) continue;
            int dik = d[i][k];
            for (int j = 0; j < n; ++j) {
                if (d[k][j] >= INF) continue;
                int nd = dik + d[k][j];
                if (nd < d[i][j]) d[i][j] = nd;
            }
        }

    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &x[i], &y[i], &dep[i]);
        --x[i];
        --y[i];
    }

    for (int i = 0; i < m; ++i) {
        int ready = dep[i] + t[x[i]][y[i]] + p[y[i]];
        for (int j = 0; j < m; ++j) {
            if (i == j || dep[i] >= dep[j]) {
                can[i][j] = 0;
                continue;
            }
            can[i][j] = (ready + d[y[i]][x[j]] <= dep[j]);
        }
    }

    for (int v = 0; v < m; ++v) matchR[v] = -1;
    int matched = 0;
    for (int u = 0; u < m; ++u) {
        memset(vis, 0, (size_t)m);
        if (augment(u)) ++matched;
    }
    printf("%d\n", m - matched);
    return 0;
}
