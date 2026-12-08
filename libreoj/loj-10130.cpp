// LOJ 10130 「一本通 4.4 例 1」点的距离
// 题意：给一棵 n 个点的树，Q 次询问 x 到 y 的距离（边权 1）。
// 做法：BFS 求深度 + 倍增 LCA，dist(x,y)=dep[x]+dep[y]-2*dep[lca]。
// 数据：n,Q <= 1e5。全程迭代/BFS，避免深链递归爆栈。
#include <cstdio>
#include <algorithm>
#include <vector>

static const int BUFSZ = 1 << 20;
static char ibuf[BUFSZ], obuf[BUFSZ];
static int ipos = 0, ilen = 0, opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUFSZ, stdin);
        ipos = 0;
        if (ilen <= 0) return EOF;
    }
    return ibuf[ipos++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == EOF) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)(neg ? -v : v);
    return true;
}

static inline void flushOut() {
    if (opos > 0) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}

static inline void writeInt(long long x) {
    if (opos + 32 > BUFSZ) flushOut();
    char tmp[24];
    int len = 0;
    if (x == 0) tmp[len++] = '0';
    else {
        bool neg = x < 0;
        unsigned long long u = neg ? (unsigned long long)(-x) : (unsigned long long)x;
        while (u) { tmp[len++] = (char)('0' + (int)(u % 10)); u /= 10; }
        if (neg) tmp[len++] = '-';
    }
    while (len > 0) obuf[opos++] = tmp[--len];
    obuf[opos++] = '\n';
}

int main() {
    int n = 0;
    if (!readInt(n) || n <= 0) { flushOut(); return 0; }

    int m = (n > 1) ? (n - 1) : 0;
    std::vector<int> head(n + 1, -1);
    std::vector<int> to(2 * m + 2, 0), nxt(2 * m + 2, 0);
    int ec = 0;
    for (int i = 0; i < m; i++) {
        int x = 1, y = 1;
        if (!readInt(x)) break;
        if (!readInt(y)) break;
        to[ec] = y; nxt[ec] = head[x]; head[x] = ec++;
        to[ec] = x; nxt[ec] = head[y]; head[y] = ec++;
    }

    // BFS 定根为 1，求 dep 与父节点
    std::vector<int> dep(n + 1, 0), par(n + 1, 1);
    std::vector<char> vis(n + 1, 0);
    std::vector<int> que(n + 1, 0);
    int qh = 0, qt = 0;
    vis[1] = 1; par[1] = 1; dep[1] = 0; que[qt++] = 1;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) { vis[v] = 1; dep[v] = dep[u] + 1; par[v] = u; que[qt++] = v; }
        }
    }

    int LOG = 1;
    while ((1 << LOG) < n) LOG++;
    LOG += 1;
    std::vector<std::vector<int> > up(LOG, std::vector<int>(n + 1, 1));
    for (int v = 1; v <= n; v++) up[0][v] = par[v];
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];

    int Q = 0;
    readInt(Q);
    for (int i = 0; i < Q; i++) {
        int x = 1, y = 1;
        if (!readInt(x)) break;
        if (!readInt(y)) break;
        if (x < 1) x = 1; if (x > n) x = n;
        if (y < 1) y = 1; if (y > n) y = n;
        long long dist;
        if (x == y) {
            dist = 0;
        } else {
            int a = x, b = y;
            if (dep[a] < dep[b]) std::swap(a, b);
            int d = dep[a] - dep[b];
            for (int k = 0; k < LOG; k++)
                if ((d >> k) & 1) a = up[k][a];
            int l = a;
            if (a != b) {
                for (int k = LOG - 1; k >= 0; k--)
                    if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
                l = up[0][a];
            }
            dist = (long long)dep[x] + dep[y] - 2LL * dep[l];
        }
        writeInt(dist);
    }
    flushOut();
    return 0;
}
