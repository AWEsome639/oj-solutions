#include <bits/stdc++.h>
using namespace std;

const int N = 8005, M = 805;
int t, n, m;
int p[N], siz[N];
int f[N][M], g[N][M], h[N][M];
struct Edge { int to, nxt; } e[N];
int head[N], tot;

void add_edge(int x, int v) {
    ++tot;
    e[tot].to = v;
    e[tot].nxt = head[x];
    head[x] = tot;
}

struct DSU {
    int fa[N], d[N];
    void init() {
        for (int i = 1; i <= n; ++i) { fa[i] = i; d[i] = 0; }
    }
    int find(int x) {
        if (x == fa[x]) return x;
        int zx = find(fa[x]);
        d[x] += d[fa[x]];
        return fa[x] = zx;
    }
    int query(int x) {
        find(x);
        return d[x];
    }
} dsu[M];

void dfs2(int x, int u, int j) {
    f[x][j] = max(f[x][j], j * (j - 1) + g[u][j] + dsu[j].query(u));
    for (int i = head[u]; i; i = e[i].nxt) {
        int v = e[i].to;
        dfs2(x, v, j + 1);
    }
}

void dfs(int x) {
    siz[x] = 1;
    for (int i = head[x]; i; i = e[i].nxt) {
        int v = e[i].to;
        dfs(v);
        siz[x] += siz[v];
        for (int j = 1; j <= m; ++j) h[x][j] += f[v][j];
    }
    for (int j = 1; j <= m; ++j) {
        f[x][j] = j * siz[x];
        int sum = 0, maxn = -1000000000;
        g[x][j] = j * siz[x];
        for (int i = head[x]; i; i = e[i].nxt) {
            int v = e[i].to;
            dsu[j].fa[v] = x;
            dsu[j].d[v] = h[x][j] - f[v][j];
            sum += f[v][j];
            maxn = max(maxn, g[v][j + 1] - f[v][j]);
        }
        g[x][j] = max(g[x][j], maxn + sum + j);
    }
    dfs2(x, x, 1);
}

int main() {
    scanf("%d", &t);
    while (t--) {
        tot = 0;
        scanf("%d %d", &n, &m);
        ++m;
        for (int i = 1; i <= n; ++i) {
            head[i] = 0;
            for (int j = 1; j <= m; ++j) f[i][j] = g[i][j] = h[i][j] = 0;
        }
        for (int i = 1; i <= m; ++i) dsu[i].init();
        for (int i = 2; i <= n; ++i) {
            scanf("%d", &p[i]);
            add_edge(p[i], i);
        }
        dfs(1);
        printf("%d\n", g[1][1]);
    }
    return 0;
}
// Time: O(n*m), Memory: O(n*m)
