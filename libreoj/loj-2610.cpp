#include <bits/stdc++.h>
using namespace std;

/* Maximum spanning tree (Kruskal), then the answer for a pair is the minimum
   edge weight on the tree path, obtained with binary lifting. */

struct Edge { int u, v, w; };
static bool cmp(const Edge& a, const Edge& b) { return a.w > b.w; }

static const int MAXN = 10005, LOG = 15;
int fa[MAXN];
int find_(int x) { while (fa[x] != x) { fa[x] = fa[fa[x]]; x = fa[x]; } return x; }

vector<int> g[MAXN];
vector<int> gw[MAXN];
int up[LOG][MAXN], mn[LOG][MAXN], dep[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 1 + 1) return 0;
    vector<Edge> es(m);
    for (int i = 0; i < m; ++i) scanf("%d %d %d", &es[i].u, &es[i].v, &es[i].w);
    sort(es.begin(), es.end(), cmp);
    for (int i = 1; i <= n; ++i) fa[i] = i;
    for (int i = 0; i < m; ++i) {
        int a = find_(es[i].u), b = find_(es[i].v);
        if (a == b) continue;
        fa[a] = b;
        g[es[i].u].push_back(es[i].v); gw[es[i].u].push_back(es[i].w);
        g[es[i].v].push_back(es[i].u); gw[es[i].v].push_back(es[i].w);
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < LOG; ++j) { up[j][i] = 0; mn[j][i] = INT_MAX; }

    /* BFS from every unvisited root to build the forest */
    vector<char> vis(n + 1, 0);
    vector<int> que;
    for (int rt = 1; rt <= n; ++rt) {
        if (vis[rt]) continue;
        vis[rt] = 1; dep[rt] = 0;
        up[0][rt] = 0; mn[0][rt] = INT_MAX;
        que.clear(); que.push_back(rt);
        for (size_t i = 0; i < que.size(); ++i) {
            int u = que[i];
            for (size_t k = 0; k < g[u].size(); ++k) {
                int v = g[u][k];
                if (vis[v]) continue;
                vis[v] = 1;
                up[0][v] = u; mn[0][v] = gw[u][k]; dep[v] = dep[u] + 1;
                for (int j = 1; j < LOG; ++j) {
                    up[j][v] = up[j - 1][up[j - 1][v]];
                    mn[j][v] = min(mn[j - 1][v], mn[j - 1][up[j - 1][v]]);
                }
                que.push_back(v);
            }
        }
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        int x, y;
        scanf("%d %d", &x, &y);
        int a = find_(x), b = find_(y);
        if (a != b) { printf("-1\n"); continue; }
        int res = INT_MAX;
        if (dep[x] < dep[y]) swap(x, y);
        int diff = dep[x] - dep[y];
        for (int j = 0; j < LOG; ++j)
            if (diff >> j & 1) { res = min(res, mn[j][x]); x = up[j][x]; }
        if (x != y) {
            for (int j = LOG - 1; j >= 0; --j)
                if (up[j][x] != up[j][y]) {
                    res = min(res, mn[j][x]); res = min(res, mn[j][y]);
                    x = up[j][x]; y = up[j][y];
                }
            res = min(res, mn[0][x]);
            res = min(res, mn[0][y]);
        }
        printf("%d\n", res);
    }
    return 0;
}
