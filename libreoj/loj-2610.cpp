// LOJ-2610 「NOIP2013」货车运输
// 题意：n 个点 m 条无向边（边权 = 限重），q 次询问 (x,y)：在 x->y 的路径上使
//       「路径最小边权」最大，输出该值；不连通输出 -1。n<=1e4, m<=5e4, q<=3e4。
// 做法：最大生成树（Kruskal 按边权降序 + 并查集）——任意两点间最优路径必在最大生成树上
//       （瓶颈路性质）；再在生成森林上倍增求 LCA，同时维护到祖先路径上的最小边权，
//       询问答案 = min(两条上升段) 。
#include <cstdio>
#include <cstring>
#include <algorithm>

static const int MAXN = 10005;
static const int MAXM = 50005;
static const int LOG = 15;          // 2^14 = 16384 >= 1e4

struct Edge {
    int u, v, w;
    bool operator<(const Edge &o) const { return w > o.w; }
};

static Edge e[MAXM];
static int parent[MAXN];

static int findRoot(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

// 生成森林（邻接表，边数 <= n-1）
static int head[MAXN], nxt[2 * MAXN], tov[2 * MAXN], wgt[2 * MAXN], ecnt = 0;

static inline void addEdge(int a, int b, int w) {
    tov[ecnt] = b; wgt[ecnt] = w; nxt[ecnt] = head[a]; head[a] = ecnt++;
}

static int up[LOG + 1][MAXN];
static int mn[LOG + 1][MAXN];
static int depth[MAXN];
static int que[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) scanf("%d %d %d", &e[i].u, &e[i].v, &e[i].w);
    std::sort(e, e + m);

    for (int i = 1; i <= n; i++) { parent[i] = i; head[i] = -1; }
    for (int i = 0; i < m; i++) {
        int ru = findRoot(e[i].u), rv = findRoot(e[i].v);
        if (ru == rv) continue;
        parent[ru] = rv;
        addEdge(e[i].u, e[i].v, e[i].w);
        addEdge(e[i].v, e[i].u, e[i].w);
    }

    // 生成森林上 BFS，求深度 / 一阶祖先 / 一阶最小边权
    memset(depth, -1, sizeof(depth));
    for (int s = 1; s <= n; s++) {
        if (depth[s] != -1) continue;
        depth[s] = 0;
        up[0][s] = s;
        mn[0][s] = 0x3f3f3f3f;
        int qh = 0, qt = 0;
        que[qt++] = s;
        while (qh < qt) {
            int u = que[qh++];
            for (int p = head[u]; p != -1; p = nxt[p]) {
                int v = tov[p];
                if (depth[v] != -1) continue;
                depth[v] = depth[u] + 1;
                up[0][v] = u;
                mn[0][v] = wgt[p];
                que[qt++] = v;
            }
        }
    }

    for (int k = 1; k <= LOG; k++) {
        for (int v = 1; v <= n; v++) {
            int mid = up[k - 1][v];
            up[k][v] = up[k - 1][mid];
            int a = mn[k - 1][v], b = mn[k - 1][mid];
            mn[k][v] = a < b ? a : b;
        }
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        int x, y;
        scanf("%d %d", &x, &y);
        if (findRoot(x) != findRoot(y)) { printf("-1\n"); continue; }
        int ans = 0x3f3f3f3f;
        if (depth[x] < depth[y]) { int t = x; x = y; y = t; }
        int diff = depth[x] - depth[y];
        for (int k = 0; k <= LOG; k++) {
            if ((diff >> k) & 1) {
                if (mn[k][x] < ans) ans = mn[k][x];
                x = up[k][x];
            }
        }
        if (x != y) {
            for (int k = LOG; k >= 0; k--) {
                if (up[k][x] != up[k][y]) {
                    if (mn[k][x] < ans) ans = mn[k][x];
                    if (mn[k][y] < ans) ans = mn[k][y];
                    x = up[k][x];
                    y = up[k][y];
                }
            }
            if (mn[0][x] < ans) ans = mn[0][x];
            if (mn[0][y] < ans) ans = mn[0][y];
        }
        printf("%d\n", ans);
    }
    return 0;
}
