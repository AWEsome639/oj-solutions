// LibreOJ #10134 「一本通 4.4 练习 1」Dis
// 树上有权距离：dist(u,v) = dep_w[u] + dep_w[v] - 2 * dep_w[lca(u,v)]
// 倍增求 LCA，BFS 预处理权值前缀和（边权非 1，必须用带权深度）。
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXN = 10005;
static const int LOG = 15;              /* 2^14 = 16384 > 1e4 */

static int n, m;
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], wt[2 * MAXN], ecnt;
static int up[LOG][MAXN];
static int depth[MAXN];                 /* 边数深度 */
static long long wdist[MAXN];           /* 带权深度 */

/* 快速读入：fread 缓冲，避免 scanf 在大输入下的开销 */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int readChar(void) {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt(void) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x * sign;
}

static inline void addEdge(int u, int v, int w) {
    to[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

static int queueBuf[MAXN];

static void build(int root) {
    int qh = 0, qt = 0;
    memset(up, 0, sizeof(up));
    for (int i = 1; i <= n; ++i) { depth[i] = 0; wdist[i] = 0; }
    queueBuf[qt++] = root;
    up[0][root] = root;
    while (qh < qt) {
        int u = queueBuf[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == up[0][u]) continue;   /* 回到父节点则跳过（根的父指向自己，仅当自环） */
            up[0][v] = u;
            depth[v] = depth[u] + 1;
            wdist[v] = wdist[u] + (long long)wt[e];
            queueBuf[qt++] = v;
        }
    }
    for (int k = 1; k < LOG; ++k)
        for (int v = 1; v <= n; ++v)
            up[k][v] = up[k - 1][up[k - 1][v]];
}

static inline int lca(int u, int v) {
    if (depth[u] < depth[v]) { int t = u; u = v; v = t; }
    int diff = depth[u] - depth[v];
    for (int k = 0; k < LOG; ++k)
        if ((diff >> k) & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

int main(void) {
    n = readInt();
    m = readInt();
    if (n <= 0) return 0;

    ecnt = 0;
    for (int i = 0; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < n - 1; ++i) {
        int x = readInt(), y = readInt(), k = readInt();
        addEdge(x, y, k);
        addEdge(y, x, k);
    }

    build(1);

    char obuf[1 << 16];
    int opos = 0;
    for (int i = 0; i < m; ++i) {
        int x = readInt(), y = readInt();
        int g = lca(x, y);
        long long ans = wdist[x] + wdist[y] - 2LL * wdist[g];
        char tmp[32];
        int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = (char)('0' + ans % 10); ans /= 10; }
        for (int j = len - 1; j >= 0; --j) {
            obuf[opos++] = tmp[j];
            if (opos == (int)sizeof(obuf) - 1) {
                obuf[opos] = '\0';
                fputs(obuf, stdout);
                opos = 0;
            }
        }
        obuf[opos++] = '\n';
        if (opos == (int)sizeof(obuf) - 1) {
            obuf[opos] = '\0';
            fputs(obuf, stdout);
            opos = 0;
        }
    }
    if (opos > 0) { obuf[opos] = '\0'; fputs(obuf, stdout); }
    return 0;
}
