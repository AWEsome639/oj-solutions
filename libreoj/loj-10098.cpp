// LOJ #10098 「一本通 3.6 例 1」分离的路径
// 原题: USACO 2006 Jan Gold "Redundant Paths" (POJ 3177)
// 题意: 连通无向图, 求最少加多少条边使图边双连通.
// 做法: Tarjan 求桥 -> 非桥边缩点成树 -> 答案 = (叶子数 + 1) / 2
// 注意: 重边用"边编号"判父边, 不能按点判父.
#include <cstdio>
#include <cstring>

static const int MAXN = 5005;
static const int MAXE = 20005;   // 2 * R, R <= 10000

static int head[MAXN], nxt[MAXE], to[MAXE];
static int ecount;
static int dfn[MAXN], low[MAXN], timer;
static bool isBridge[MAXE];
static int comp[MAXN], cnum;
static int deg[MAXN];
static int stk[MAXN];

static void initGraph(int n) {
    ecount = 0;
    timer = 0;
    cnum = 0;
    for (int i = 0; i <= n + 1; ++i) {
        head[i] = -1;
        dfn[i] = 0;
        low[i] = 0;
        comp[i] = 0;
        deg[i] = 0;
    }
    memset(isBridge, 0, sizeof(isBridge));
}

static void addEdge(int u, int v) {
    to[ecount] = v;
    nxt[ecount] = head[u];
    head[u] = ecount++;
}

// 边编号成对出现: 2k 与 2k+1 互为反向边
static void tarjan(int u, int pe) {
    dfn[u] = low[u] = ++timer;
    for (int e = head[u]; e != -1; e = nxt[e]) {
        if (e == (pe ^ 1)) continue;          // 只跳过来时的那条边本身
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            if (low[v] < low[u]) low[u] = low[v];
            if (low[v] > dfn[u]) {
                isBridge[e] = true;
                isBridge[e ^ 1] = true;
            }
        } else if (dfn[v] < low[u]) {
            low[u] = dfn[v];
        }
    }
}

static int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * sign;
}

int main() {
    int F = readInt();
    int R = readInt();

    initGraph(F);

    for (int i = 0; i < R; ++i) {
        int u = readInt();
        int v = readInt();
        addEdge(u, v);
        addEdge(v, u);
    }

    for (int i = 1; i <= F; ++i) {
        if (dfn[i] == 0) tarjan(i, -1);
    }

    // 只走非桥边, 缩成边双连通分量
    for (int i = 1; i <= F; ++i) {
        if (comp[i] == 0) {
            ++cnum;
            int top = 0;
            stk[top++] = i;
            comp[i] = cnum;
            while (top > 0) {
                int u = stk[--top];
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    if (isBridge[e]) continue;
                    int v = to[e];
                    if (comp[v] == 0) {
                        comp[v] = cnum;
                        stk[top++] = v;
                    }
                }
            }
        }
    }

    // 桥构成树, 统计每个分量的度
    for (int e = 0; e < ecount; e += 2) {
        if (isBridge[e]) {
            ++deg[comp[to[e]]];
            ++deg[comp[to[e ^ 1]]];
        }
    }

    if (cnum <= 1) {
        puts("0");
    } else {
        int leaves = 0;
        for (int i = 1; i <= cnum; ++i) {
            if (deg[i] == 1) ++leaves;
        }
        printf("%d\n", (leaves + 1) / 2);
    }
    return 0;
}
