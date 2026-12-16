#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2505;
const int MAXE = 5005;

int n, m;
char g[60][60];
int rid[60][60], cid[60][60];

int head[MAXN], nxt[MAXE], to[MAXE], ecnt;
int matchR[MAXN], visited[MAXN], visTag;

void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (visited[v] == visTag) continue;
        visited[v] = visTag;
        if (matchR[v] == 0 || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%s", g[i] + 1);

    /* Number horizontal blocks: cells in the same row separated by '#' */
    int rows = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (g[i][j] == '#') continue;
            if (j == 1 || g[i][j - 1] == '#') ++rows;
            rid[i][j] = rows;
        }
    }

    /* Number vertical blocks: cells in the same column separated by '#' */
    int cols = 0;
    for (int j = 1; j <= m; ++j) {
        for (int i = 1; i <= n; ++i) {
            if (g[i][j] == '#') continue;
            if (i == 1 || g[i - 1][j] == '#') ++cols;
            cid[i][j] = cols;
        }
    }

    /* Each empty cell links its horizontal block with its vertical block;
       a maximum set of non-conflicting bombs is a maximum matching. */
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (g[i][j] == '*') addEdge(rid[i][j], cid[i][j]);
        }
    }

    int ans = 0;
    for (int u = 1; u <= rows; ++u) {
        ++visTag;
        if (dfs(u)) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
