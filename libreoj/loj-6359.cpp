/* two-colour board: edges join equal-colour neighbours, so answer = 2 * maximum matching */
#include <cstdio>
#include <cstring>

static const int MAXV = 90005;
static int n;
static int col[905][305];
static int matchL[MAXV], matchR[MAXV], dist[MAXV];
static int que[MAXV];
static int V;

static inline int idOf(int r, int c) { return r * n + c; }

static inline int neighbor(int v, int k) {
    int r = v / n, c = v % n;
    if (k == 0) { if (r > 0) return v - n; return -1; }
    if (k == 1) { if (r + 1 < n) return v + n; return -1; }
    if (k == 2) { if (c > 0) return v - 1; return -1; }
    if (c + 1 < n) return v + 1;
    return -1;
}

static bool bfs() {
    int h = 0, t = 0;
    for (int v = 0; v < V; ++v) {
        if (((v / n) + (v % n)) & 1) continue;
        if (matchL[v] == -1) { dist[v] = 0; que[t++] = v; }
        else dist[v] = -1;
    }
    bool found = false;
    while (h < t) {
        int u = que[h++];
        for (int k = 0; k < 4; ++k) {
            int v = neighbor(u, k);
            if (v < 0 || col[v / n][v % n] != col[u / n][u % n]) continue;
            int w = matchR[v];
            if (w == -1) found = true;
            else if (dist[w] == -1) { dist[w] = dist[u] + 1; que[t++] = w; }
        }
    }
    return found;
}

static bool dfs(int u) {
    for (int k = 0; k < 4; ++k) {
        int v = neighbor(u, k);
        if (v < 0 || col[v / n][v % n] != col[u / n][u % n]) continue;
        int w = matchR[v];
        if (w == -1 || (dist[w] == dist[u] + 1 && dfs(w))) {
            matchL[u] = v; matchR[v] = u;
            return true;
        }
    }
    dist[u] = -1;
    return false;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) scanf("%d", &col[i][j]);
    V = n * n;
    for (int i = 0; i < V; ++i) { matchL[i] = -1; matchR[i] = -1; }
    int got = 0;
    while (bfs()) {
        for (int v = 0; v < V; ++v) {
            if (((v / n) + (v % n)) & 1) continue;
            if (matchL[v] == -1 && dfs(v)) ++got;
        }
    }
    printf("%d\n", got * 2);
    return 0;
}
