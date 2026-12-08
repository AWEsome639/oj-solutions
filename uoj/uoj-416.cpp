// UOJ #416 【APIO2018】铁人两项
// 统计有序三元组 (s,c,f)，s,c,f 两两不同，且存在 s->f 的简单路径经过 c。
// 做法：建立点双连通分量（圆方树）。
//   对每个方块 B，方块点权 = |B|（该点双内不同点数）；圆点（原图点）权 = -1。
//   对任意有序对 (s,f)（s!=f），可作为 c 的顶点数 = 圆方树上 s..f 路径的点权之和。
//   故答案为 sum over v: weight(v) * (#有序对(s,f) 其路径经过 v)。
//   分类：
//     圆点 v：cnt = 2*(N-1) + (N-1)^2 - sum a_i^2   （N 为本连通块圆点数；a_i 为删去 v 后各分量圆点数）
//     方点 v：cnt = N^2 - sum a_i^2
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

static const int MAXN = 100005;
static const int MAXM = 200005;
static const int MAXT = MAXN + MAXM + 5;          // 圆方树点数 n + 方块数
static const int MAXTE = 4 * MAXM + 10;           // 圆方树边（有向）上限

int n, m;

// ---------- 原图邻接表（有向边成对存，e^1 为反向） ----------
int ghead[MAXN], gnxt[2 * MAXM + 5], gto[2 * MAXM + 5], gcnt;

static inline void gadd(int u, int v) {
    gto[gcnt] = v; gnxt[gcnt] = ghead[u]; ghead[u] = gcnt++;
}

// ---------- Tarjan 求点双（迭代版，避免深递归爆栈） ----------
int dfn[MAXN], low[MAXN], itp[MAXN], pedge[MAXN];
int timer_;
int estk[2 * MAXM + 5], etop;      // 边栈（存有向边下标）

std::vector<std::vector<int> > bverts;   // 每个方块的点（下标 0..nb-1）
std::vector<int> blksz;                  // 每个方块的不同点数

// ---------- 圆方树邻接表 ----------
int thead[MAXT], tnxt[MAXTE], tto[MAXTE], tcnt;

static inline void tadd(int u, int v) {
    tto[tcnt] = v; tnxt[tcnt] = thead[u]; thead[u] = tcnt++;
}

int par[MAXT], ord[MAXT], ocnt;
long long sz[MAXT];                // 子树内圆点数

int main() {
    // 读入
    {
        int c = getchar();
        while (c != '-' && (c < '0' || c > '9')) c = getchar();
        int sgn = 1;
        if (c == '-') { sgn = -1; c = getchar(); }
        int x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
        n = sgn * x;
        while (c < '0' || c > '9') c = getchar();
        x = 0;
        while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
        m = x;
    }

    memset(ghead, -1, sizeof(ghead));
    gcnt = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        // 快速读两个整数
        int c = getchar();
        while (c < '0' || c > '9') c = getchar();
        u = 0;
        while (c >= '0' && c <= '9') { u = u * 10 + (c - '0'); c = getchar(); }
        while (c < '0' || c > '9') c = getchar();
        v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getchar(); }
        gadd(u, v);
        gadd(v, u);
    }

    // ---------- 迭代 Tarjan：点双 ----------
    memset(dfn, 0, sizeof(dfn));
    timer_ = 0;
    for (int s = 1; s <= n; ++s) {
        if (dfn[s]) continue;
        dfn[s] = low[s] = ++timer_;
        itp[s] = ghead[s];
        pedge[s] = -1;
        etop = 0;
        int stk[MAXN], sttop = 0;
        stk[sttop++] = s;
        while (sttop > 0) {
            int v = stk[sttop - 1];
            int e = itp[v];
            if (e != -1) {
                itp[v] = gnxt[e];
                if (pedge[v] != -1 && e == (pedge[v] ^ 1)) continue;  // 跳过父边反向
                int u = gto[e];
                if (!dfn[u]) {
                    dfn[u] = low[u] = ++timer_;
                    itp[u] = ghead[u];
                    pedge[u] = e;
                    estk[etop++] = e;
                    stk[sttop++] = u;
                } else if (dfn[u] < dfn[v]) {         // 回边（指向祖先）
                    estk[etop++] = e;
                    if (dfn[u] < low[v]) low[v] = dfn[u];
                }
                // dfn[u] > dfn[v]：指向已访问后代，无向图 DFS 中不贡献新信息
            } else {
                --sttop;
                if (sttop > 0) {
                    int p = stk[sttop - 1];
                    if (low[v] < low[p]) low[p] = low[v];
                    if (low[v] >= dfn[p]) {
                        // 弹边成块，直到 pedge[v]
                        std::vector<int> vs;
                        while (true) {
                            int ee = estk[--etop];
                            vs.push_back(gto[ee]);
                            vs.push_back(gto[ee ^ 1]);
                            if (ee == pedge[v]) break;
                        }
                        std::sort(vs.begin(), vs.end());
                        vs.erase(std::unique(vs.begin(), vs.end()), vs.end());
                        bverts.push_back(std::vector<int>());
                        bverts.back().swap(vs);
                        blksz.push_back((int)bverts.back().size());
                    }
                }
            }
        }
    }

    int nb = (int)bverts.size();
    int tot = n + nb;

    // ---------- 建圆方树 ----------
    memset(thead, -1, sizeof(int) * (tot + 1));
    tcnt = 0;
    for (int b = 0; b < nb; ++b) {
        int sq = n + 1 + b;
        const std::vector<int>& vs = bverts[b];
        for (size_t i = 0; i < vs.size(); ++i) {
            tadd(sq, vs[i]);
            tadd(vs[i], sq);
        }
    }

    // ---------- 逐连通块统计 ----------
    std::vector<int> vis(tot + 1, 0);
    long long ans = 0;
    for (int root = 1; root <= tot; ++root) {
        if (vis[root]) continue;
        // 迭代 DFS 取前序
        ocnt = 0;
        ord[ocnt++] = root;
        vis[root] = 1;
        par[root] = 0;
        for (int i = 0; i < ocnt; ++i) {
            int v = ord[i];
            for (int e = thead[v]; e != -1; e = tnxt[e]) {
                int u = tto[e];
                if (vis[u]) continue;
                vis[u] = 1;
                par[u] = v;
                ord[ocnt++] = u;
            }
        }
        // 初始化 sz 并自底向上累加
        for (int i = 0; i < ocnt; ++i) {
            int v = ord[i];
            sz[v] = (v <= n) ? 1 : 0;
        }
        for (int i = ocnt - 1; i >= 1; --i) {
            int v = ord[i];
            sz[par[v]] += sz[v];
        }
        long long N = sz[root];

        // 逐点计算贡献
        for (int i = 0; i < ocnt; ++i) {
            int v = ord[i];
            long long sq = 0;
            long long up = N - sz[v];
            sq += up * up;
            for (int e = thead[v]; e != -1; e = tnxt[e]) {
                int u = tto[e];
                if (u == par[v]) continue;
                sq += sz[u] * sz[u];
            }
            if (v <= n) {
                long long S = N - 1;
                long long cnt = 2 * S + S * S - sq;
                ans -= cnt;                       // 圆点权 -1
            } else {
                long long cnt = N * N - sq;
                ans += (long long)blksz[v - n - 1] * cnt;   // 方点权 |B|
            }
        }
    }

    printf("%lld\n", ans);
    return 0;
}
