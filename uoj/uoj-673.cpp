// UOJ #673 【NOI2021】轻重边
// 传统题（标准输入输出，无 grader / 无 SPJ / 非 output-only）
// 做法：颜色 + 树链剖分 + 线段树
//   每次 1 操作给路径上所有点染新时间戳 t（初值 0），则一条边 (u,v) 为重边
//   <=> col[u]==col[v] 且 col[u]!=0。
//   线段树维护按 dfs 序的相邻同色（非零）对数，链上区间求和，
//   路径查询按 u 侧 / v 侧分别合并，两侧在 LCA 处对接。
#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static const int MAXE = 200005;

static int ehead[MAXN], eto[MAXE], enxt[MAXE], ecnt;
static int par_[MAXN], dep_[MAXN], sz_[MAXN], heavy_[MAXN], top_[MAXN], dfn_[MAXN];
static int ord_[MAXN], stk_[MAXN];

static int lc[4 * MAXN], rc[4 * MAXN], cc[4 * MAXN], lz[4 * MAXN];

static char inbuf[1 << 22];
static int bufpos = 0, buflen = 0;

static inline int getch() {
    if (bufpos == buflen) {
        buflen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        bufpos = 0;
        if (buflen <= 0) return -1;
    }
    return (int)(unsigned char)inbuf[bufpos++];
}

static inline int readInt() {
    int c = getch();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return 0;
        c = getch();
    }
    int s = 1;
    if (c == '-') { s = -1; c = getch(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getch(); }
    return x * s;
}

static char outbuf[1 << 22];
static int outpos = 0;

static inline void writeInt(int x) {
    if (x == 0) { outbuf[outpos++] = '0'; outbuf[outpos++] = '\n'; return; }
    if (x < 0) { outbuf[outpos++] = '-'; x = -x; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf[outpos++] = tmp[--t];
    outbuf[outpos++] = '\n';
}

struct Node {
    int l, r, c;
    bool e;
};

static inline Node mkNode(int l, int r, int c, bool e) {
    Node z;
    z.l = l; z.r = r; z.c = c; z.e = e;
    return z;
}

static inline Node mergeNode(const Node &a, const Node &b) {
    if (!a.e) return b;
    if (!b.e) return a;
    Node z;
    z.e = true;
    z.l = a.l;
    z.r = b.r;
    z.c = a.c + b.c + ((a.r == b.l && a.r != 0) ? 1 : 0);
    return z;
}

static inline Node flipNode(const Node &a) {
    Node z = a;
    z.l = a.r;
    z.r = a.l;
    return z;
}

static inline void applyTag(int o, int l, int r, int v) {
    lc[o] = v;
    rc[o] = v;
    cc[o] = (v == 0) ? 0 : (r - l);
    lz[o] = v;
}

static inline void pushDown(int o, int l, int r) {
    if (lz[o] >= 0) {
        int mid = (l + r) >> 1;
        applyTag(o << 1, l, mid, lz[o]);
        applyTag(o << 1 | 1, mid + 1, r, lz[o]);
        lz[o] = -1;
    }
}

static void buildTree(int o, int l, int r) {
    lc[o] = 0;
    rc[o] = 0;
    cc[o] = 0;
    lz[o] = -1;
    if (l == r) return;
    int mid = (l + r) >> 1;
    buildTree(o << 1, l, mid);
    buildTree(o << 1 | 1, mid + 1, r);
}

static void assignRange(int o, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) { applyTag(o, l, r, v); return; }
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) assignRange(o << 1, l, mid, ql, qr, v);
    if (qr > mid) assignRange(o << 1 | 1, mid + 1, r, ql, qr, v);
    lc[o] = lc[o << 1];
    rc[o] = rc[o << 1 | 1];
    cc[o] = cc[o << 1] + cc[o << 1 | 1] + ((rc[o << 1] == lc[o << 1 | 1] && rc[o << 1] != 0) ? 1 : 0);
}

static Node queryRange(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return mkNode(lc[o], rc[o], cc[o], true);
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (qr <= mid) return queryRange(o << 1, l, mid, ql, qr);
    if (ql > mid) return queryRange(o << 1 | 1, mid + 1, r, ql, qr);
    Node a = queryRange(o << 1, l, mid, ql, qr);
    Node b = queryRange(o << 1 | 1, mid + 1, r, ql, qr);
    return mergeNode(a, b);
}

int main() {
    int T = readInt();
    for (int tc = 0; tc < T; ++tc) {
        int n = readInt();
        int m = readInt();
        ecnt = 0;
        for (int i = 1; i <= n; ++i) ehead[i] = 0;
        for (int i = 1; i < n; ++i) {
            int u = readInt(), v = readInt();
            eto[++ecnt] = v; enxt[ecnt] = ehead[u]; ehead[u] = ecnt;
            eto[++ecnt] = u; enxt[ecnt] = ehead[v]; ehead[v] = ecnt;
        }
        // 迭代求 dfs 序（避免深链爆栈）
        int sp = 0, cnt = 0;
        par_[1] = 0;
        dep_[1] = 0;
        stk_[sp++] = 1;
        while (sp > 0) {
            int x = stk_[--sp];
            ord_[cnt++] = x;
            for (int i = ehead[x]; i; i = enxt[i]) {
                int y = eto[i];
                if (y == par_[x]) continue;
                par_[y] = x;
                dep_[y] = dep_[x] + 1;
                stk_[sp++] = y;
            }
        }
        for (int i = 1; i <= n; ++i) { sz_[i] = 1; heavy_[i] = 0; }
        for (int i = cnt - 1; i > 0; --i) {
            int x = ord_[i];
            int p = par_[x];
            sz_[p] += sz_[x];
            if (heavy_[p] == 0 || sz_[x] > sz_[heavy_[p]]) heavy_[p] = x;
        }
        // 剖分：链内 dfn 递增
        int cur = 0;
        for (int i = 0; i < cnt; ++i) {
            int x = ord_[i];
            if (x == 1 || heavy_[par_[x]] != x) {
                for (int y = x; y; y = heavy_[y]) {
                    top_[y] = x;
                    dfn_[y] = ++cur;
                }
            }
        }
        buildTree(1, 1, n);
        int timer = 0;
        for (int i = 0; i < m; ++i) {
            int op = readInt();
            int a = readInt();
            int b = readInt();
            if (op == 1) {
                ++timer;
                int u = a, v = b;
                while (top_[u] != top_[v]) {
                    if (dep_[top_[u]] < dep_[top_[v]]) { int t = u; u = v; v = t; }
                    assignRange(1, 1, n, dfn_[top_[u]], dfn_[u], timer);
                    u = par_[top_[u]];
                }
                if (dep_[u] > dep_[v]) { int t = u; u = v; v = t; }
                assignRange(1, 1, n, dfn_[u], dfn_[v], timer);
            } else {
                Node A = mkNode(0, 0, 0, false);
                Node B = mkNode(0, 0, 0, false);
                int u = a, v = b;
                while (top_[u] != top_[v]) {
                    if (dep_[top_[u]] > dep_[top_[v]]) {
                        A = mergeNode(A, flipNode(queryRange(1, 1, n, dfn_[top_[u]], dfn_[u])));
                        u = par_[top_[u]];
                    } else {
                        B = mergeNode(queryRange(1, 1, n, dfn_[top_[v]], dfn_[v]), B);
                        v = par_[top_[v]];
                    }
                }
                if (dep_[u] > dep_[v]) {
                    A = mergeNode(A, flipNode(queryRange(1, 1, n, dfn_[v], dfn_[u])));
                } else {
                    B = mergeNode(queryRange(1, 1, n, dfn_[u], dfn_[v]), B);
                }
                writeInt(mergeNode(A, B).c);
            }
        }
    }
    if (outpos > 0) fwrite(outbuf, 1, (size_t)outpos, stdout);
    return 0;
}
