// UOJ #545 【WC2020】有根树
// O((n+q) log n): 结论(A=w前缀) + 重链剖分 + 树状数组 + 值域桶链表
// 路线见 uoj-545.md（mrsrz 题解）。仅标准输入，超限 abort()。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <algorithm>
using namespace std;

static const int MAXN = 500005;

static int n, m;
static int head[MAXN], cntE;
static int to[MAXN << 1], nxt[MAXN << 1];
static int sz[MAXN], son[MAXN], fa[MAXN], tp[MAXN], dfn[MAXN], idfn[MAXN], idx;
static int BIT[MAXN];
static int X, Y;
static bool inX[MAXN];

static inline void bitAdd(int i, int x) { for (; i <= n; i += i & -i) BIT[i] += x; }
static inline int bitAsk(int i) { int s = 0; for (; i; i &= i - 1) s += BIT[i]; return s; }
static inline int subW(int u) { return bitAsk(dfn[u] + sz[u] - 1) - bitAsk(dfn[u] - 1); }

struct Bucket {
    int pre[MAXN], nxt[MAXN], hd[MAXN];
    void insert(int x, int v) {
        int t = hd[v];
        if (!t) hd[v] = x, pre[x] = nxt[x] = 0;
        else nxt[x] = t, pre[t] = x, hd[v] = x, pre[x] = 0;
    }
    void erase(int x, int v) {
        if (x == hd[v]) { hd[v] = nxt[x]; if (nxt[x]) pre[nxt[x]] = 0; }
        else { nxt[pre[x]] = nxt[x]; if (nxt[x]) pre[nxt[x]] = pre[x]; }
        pre[x] = nxt[x] = 0;
    }
    inline int get(int v) const { return hd[v]; }
} bc[2];   // bc[0]: A 中按 w 分桶(取 min)   bc[1]: B 中按 w 分桶(取 max)

struct Ldata {
    set<int> sX, sY;      // 按 dfn 存；A 的 min w 在链最深(dfn 最大)，B 的 max w 在链最浅(dfn 最小)
    int _X, _Y, wx, wy;
    void insertX(int x, int w) {
        sX.insert(dfn[x]);
        if (!wx || wx > w) {
            if (_X) bc[0].erase(_X, wx);
            _X = x, wx = w;
            bc[0].insert(_X, w);
        }
    }
    void insertY(int x, int w) {
        sY.insert(dfn[x]);
        if (!wy || wy < w) {
            if (_Y) bc[1].erase(_Y, wy);
            _Y = x, wy = w;
            bc[1].insert(_Y, w);
        }
    }
    void eraseX(int x, int) {
        sX.erase(dfn[x]);
        if (_X == x) {
            bc[0].erase(_X, wx);
            if (!sX.empty()) {
                _X = idfn[*sX.rbegin()];
                wx = subW(_X);
                bc[0].insert(_X, wx);
            } else _X = wx = 0;
        }
    }
    void eraseY(int x, int) {
        sY.erase(dfn[x]);
        if (_Y == x) {
            bc[1].erase(_Y, wy);
            if (!sY.empty()) {
                _Y = idfn[*sY.begin()];
                wy = subW(_Y);
                bc[1].insert(_Y, wy);
            } else _Y = wy = 0;
        }
    }
} dt[MAXN];

static void insertNode(int x) {
    bitAdd(dfn[x], 1);
    for (int v = x; v; v = fa[tp[v]]) {
        Ldata &nw = dt[tp[v]];
        if (nw._X && dfn[tp[v]] <= dfn[nw._X] && dfn[nw._X] <= dfn[v]) {
            bc[0].erase(nw._X, nw.wx);
            bc[0].insert(nw._X, ++nw.wx);
        }
        if (nw._Y && dfn[tp[v]] <= dfn[nw._Y] && dfn[nw._Y] <= dfn[v]) {
            bc[1].erase(nw._Y, nw.wy);
            bc[1].insert(nw._Y, ++nw.wy);
        }
        if (nw.wy && nw.wy > Y) {
            const int id = nw._Y, w = nw.wy;
            nw.eraseY(id, w);
            nw.insertX(id, w);
            inX[id] = true;
            ++X;
        }
    }
    Ldata &nw = dt[tp[x]];
    int w = subW(x);
    if (w > Y) nw.insertX(x, w), ++X, inX[x] = true;
    else nw.insertY(x, w);
}

static void eraseNode(int x) {
    Ldata &nw = dt[tp[x]];
    int w = subW(x);
    if (inX[x]) nw.eraseX(x, w), --X, inX[x] = false;
    else nw.eraseY(x, w);
    bitAdd(dfn[x], -1);
    for (int v = x; v; v = fa[tp[v]]) {
        Ldata &c = dt[tp[v]];
        if (c._X && dfn[tp[v]] <= dfn[c._X] && dfn[c._X] <= dfn[v]) {
            bc[0].erase(c._X, c.wx);
            bc[0].insert(c._X, --c.wx);
        }
        if (c._Y && dfn[tp[v]] <= dfn[c._Y] && dfn[c._Y] <= dfn[v]) {
            bc[1].erase(c._Y, c.wy);
            bc[1].insert(c._Y, --c.wy);
        }
        if (c.wx && c.wx < Y) {
            const int id = c._X, ww = c.wx;
            c.eraseX(id, ww);
            c.insertY(id, ww);
            inX[id] = false;
            --X;
        }
    }
}

// ---------- fast IO (流式，缓冲区与输入总长无关) ----------
static char ibuf[1 << 20];
static size_t ilen, ipos;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c < 0) return 0; c = gc(); }
    int sgn = 1;
    if (c == '-') sgn = -1, c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') x = x * 10 + (c - '0'), c = gc();
    return x * sgn;
}
static char obuf[1 << 22];
static int olen;
static inline void writeInt(int x) {
    if (olen + 12 > (int)sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
    if (x == 0) { obuf[olen++] = '0'; obuf[olen++] = '\n'; return; }
    char tmp[12]; int t = 0;
    while (x) tmp[t++] = char('0' + x % 10), x /= 10;
    while (t) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}

int main() {
    ilen = ipos = 0;
    n = readInt();
    if (n < 1 || n > 500000) abort();   // 超限直接失败，不做未定义读
    for (int i = 1; i < n; ++i) {
        int u = readInt(), v = readInt();
        to[++cntE] = v, nxt[cntE] = head[u], head[u] = cntE;
        to[++cntE] = u, nxt[cntE] = head[v], head[v] = cntE;
    }
    // ---- 迭代求 fa/dep/sz/son（避免链上递归爆栈）----
    static int ord[MAXN], stk[MAXN];
    int oc = 0, sp = 0;
    fa[1] = 0, stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        ord[oc++] = u;
        for (int e = head[u]; e; e = nxt[e])
            if (to[e] != fa[u]) { fa[to[e]] = u, stk[sp++] = to[e]; }
    }
    for (int i = 0; i < oc; ++i) sz[ord[i]] = 1, son[ord[i]] = 0;
    for (int i = oc - 1; i > 0; --i) {
        int u = ord[i], p = fa[u];
        sz[p] += sz[u];
        if (!son[p] || sz[son[p]] < sz[u]) son[p] = u;
    }
    // ---- 迭代分配 dfn：重链连续，轻子树后处理（仍保证子树区间连续）----
    static int chstk[MAXN];
    int cs = 0;
    chstk[cs++] = 1, tp[1] = 1;
    while (cs) {
        int u = chstk[--cs];
        for (int v = u; v; v = son[v]) {
            dfn[v] = ++idx, idfn[idx] = v, tp[v] = tp[u];
            for (int e = head[v]; e; e = nxt[e])
                if (to[e] != fa[v] && to[e] != son[v]) tp[to[e]] = to[e], chstk[cs++] = to[e];
        }
    }
    m = readInt();
    if (m < 0) abort();
    X = Y = 0;
    for (int i = 0; i < m; ++i) {
        int op = readInt(), v = readInt();
        if (op == 1) insertNode(v); else eraseNode(v);
        while (X > Y) {
            int id = bc[0].get(Y);
            if (id) {
                int w = subW(id);
                dt[tp[id]].eraseX(id, w);
                dt[tp[id]].insertY(id, w);
                inX[id] = false;
                --X;
            } else ++Y;
        }
        while (X < Y) {
            int id = bc[1].get(Y);
            if (id) {
                int w = subW(id);
                dt[tp[id]].eraseY(id, w);
                dt[tp[id]].insertX(id, w);
                inX[id] = true;
                ++X;
            } else --Y;
        }
        writeInt(X);
    }
    fwrite(obuf, 1, olen, stdout);
    return 0;
}
