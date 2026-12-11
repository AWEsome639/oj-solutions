#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 100 * 100 + 5;
static const int MAXE = 4 * MAXV + 5;

static int n, m, V;
static char grid[105][105];
static int cid[105][105];
static int cx[MAXV], cy[MAXV];
static int colr[MAXV];
static int stt[MAXV + 1], adj[MAXE], degv[MAXV], pos[MAXV];
static int matchL[MAXV], matchR[MAXV], distL[MAXV];
static int que[MAXV], inF[MAXV];

static bool hkBfs() {
    int qh = 0, qt = 0;
    for (int u = 0; u < V; ++u) {
        if (colr[u] != 0) continue;
        if (matchL[u] == -1) { distL[u] = 0; que[qt++] = u; }
        else distL[u] = -1;
    }
    bool found = false;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = stt[u]; e < stt[u + 1]; ++e) {
            int v = adj[e];
            int w = matchR[v];
            if (w == -1) found = true;
            else if (distL[w] == -1) { distL[w] = distL[u] + 1; que[qt++] = w; }
        }
    }
    return found;
}

static bool hkDfs(int u) {
    for (int e = stt[u]; e < stt[u + 1]; ++e) {
        int v = adj[e];
        int w = matchR[v];
        if (w == -1 || (distL[w] == distL[u] + 1 && hkDfs(w))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    distL[u] = -1;
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%100s", grid[i]) != 1) return 0;
    }
    V = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == '#') {
                cid[i][j] = -1;
            } else {
                cid[i][j] = V;
                cx[V] = i;
                cy[V] = j;
                colr[V] = (i + j) & 1;
                ++V;
            }
        }
    }
    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};
    for (int u = 0; u < V; ++u) degv[u] = 0;
    for (int u = 0; u < V; ++u) {
        int i = cx[u], j = cy[u];
        for (int d = 0; d < 4; ++d) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
            if (cid[ni][nj] < 0) continue;
            ++degv[u];
        }
    }
    stt[0] = 0;
    for (int u = 0; u < V; ++u) stt[u + 1] = stt[u] + degv[u];
    for (int u = 0; u < V; ++u) pos[u] = stt[u];
    for (int u = 0; u < V; ++u) {
        int i = cx[u], j = cy[u];
        for (int d = 0; d < 4; ++d) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
            if (cid[ni][nj] < 0) continue;
            adj[pos[u]++] = cid[ni][nj];
        }
    }
    for (int u = 0; u < V; ++u) { matchL[u] = -1; matchR[u] = -1; }
    while (hkBfs()) {
        for (int u = 0; u < V; ++u) {
            if (colr[u] == 0 && matchL[u] == -1 && distL[u] == 0) hkDfs(u);
        }
    }
    memset(inF, 0, sizeof(int) * (size_t)V);
    int qh = 0, qt = 0;
    for (int u = 0; u < V; ++u) {
        bool freev = (colr[u] == 0) ? (matchL[u] == -1) : (matchR[u] == -1);
        if (freev) { inF[u] = 1; que[qt++] = u; }
    }
    while (qh < qt) {
        int x = que[qh++];
        for (int e = stt[x]; e < stt[x + 1]; ++e) {
            int y = adj[e];
            if (colr[x] == 0) { if (matchL[x] == y) continue; }
            else { if (matchR[x] == y) continue; }
            int z = (colr[y] == 0) ? matchL[y] : matchR[y];
            if (z == -1) {
                if (!inF[y]) { inF[y] = 1; que[qt++] = y; }
            } else if (!inF[z]) {
                inF[z] = 1;
                que[qt++] = z;
            }
        }
    }
    int cnt = 0;
    for (int u = 0; u < V; ++u) if (inF[u]) ++cnt;
    if (cnt == 0) {
        printf("LOSE\n");
    } else {
        printf("WIN\n");
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int u = cid[i][j];
                if (u >= 0 && inF[u]) printf("%d %d\n", i + 1, j + 1);
            }
        }
    }
    return 0;
}
