// UOJ #274 【清华集训2016】温暖会指引我们前行
// 最大生成树（按温度）+ LCT 维护路径和 / 路径最小温度边
#include <cstdio>

static const int MAXN = 400010;
static const int BIGT = 1073741823;

static int son[2][MAXN], fa[MAXN];
static int tv[MAXN], elen[MAXN], mnv[MAXN];
static long long sm[MAXN];
static bool rv[MAXN];
static int eU[MAXN], eV[MAXN];
static int stk[MAXN];

static inline bool isroot(int x) {
    int f = fa[x];
    return f == 0 || (son[0][f] != x && son[1][f] != x);
}

static inline void pushup(int x) {
    int l = son[0][x], r = son[1][x];
    sm[x] = sm[l] + sm[r] + elen[x];
    int b = x;
    if (l && tv[mnv[l]] < tv[b]) b = mnv[l];
    if (r && tv[mnv[r]] < tv[b]) b = mnv[r];
    mnv[x] = b;
}

static inline void applyrev(int x) {
    if (!x) return;
    int a = son[0][x];
    son[0][x] = son[1][x];
    son[1][x] = a;
    rv[x] = !rv[x];
}

static inline void pushdown(int x) {
    if (rv[x]) {
        applyrev(son[0][x]);
        applyrev(son[1][x]);
        rv[x] = false;
    }
}

static inline void rot(int x) {
    int f = fa[x], g = fa[f];
    int d = (son[1][f] == x);
    if (!isroot(f)) son[son[1][g] == f][g] = x;
    fa[x] = g;
    son[d][f] = son[d ^ 1][x];
    if (son[d][f]) fa[son[d][f]] = f;
    son[d ^ 1][x] = f;
    fa[f] = x;
    pushup(f);
    pushup(x);
}

static void splay(int x) {
    int top = 0, y = x;
    stk[++top] = y;
    while (!isroot(y)) {
        y = fa[y];
        stk[++top] = y;
    }
    while (top) pushdown(stk[top--]);
    while (!isroot(x)) {
        int f = fa[x], g = fa[f];
        if (!isroot(f)) {
            if ((son[1][f] == x) == (son[1][g] == f)) rot(f);
            else rot(x);
        }
        rot(x);
    }
}

static void access(int x) {
    int y = 0;
    while (x) {
        splay(x);
        son[1][x] = y;
        pushup(x);
        y = x;
        x = fa[x];
    }
}

static void makeroot(int x) {
    access(x);
    splay(x);
    applyrev(x);
}

static int findroot(int x) {
    access(x);
    splay(x);
    while (son[0][x]) {
        pushdown(x);
        x = son[0][x];
    }
    splay(x);
    return x;
}

static void cut(int u, int v) {
    makeroot(u);
    access(v);
    splay(v);
    son[0][v] = 0;
    fa[u] = 0;
    pushup(v);
}

static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static inline int readWord() {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    if (c == -1) return 0;
    int h = c;
    while (c > ' ' && c != -1) c = gc();
    return h;
}

static char obuf[1 << 22];
static int olen = 0;

static inline void flushOut() {
    if (olen) {
        fwrite(obuf, 1, (size_t)olen, stdout);
        olen = 0;
    }
}

static inline void writeLL(long long x) {
    if (olen > (1 << 22) - 64) flushOut();
    if (x < 0) {
        obuf[olen++] = '-';
        x = -x;
    }
    char tmp[24];
    int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x) {
        tmp[k++] = (char)('0' + (int)(x % 10));
        x /= 10;
    }
    while (k) obuf[olen++] = tmp[--k];
    obuf[olen++] = '\n';
}

int main() {
    int n = readInt();
    int m = readInt();
    int total = n + m;
    for (int i = 1; i <= total; ++i) {
        tv[i] = BIGT;
        mnv[i] = i;
    }
    for (int i = 0; i < m; ++i) {
        int c = readWord();
        if (c == 'f') {
            int id = readInt();
            int u = readInt() + 1;
            int v = readInt() + 1;
            int t = readInt();
            int l = readInt();
            int e = n + id + 1;
            tv[e] = t;
            elen[e] = l;
            mnv[e] = e;
            sm[e] = l;
            eU[e] = u;
            eV[e] = v;
            if (findroot(u) != findroot(v)) {
                makeroot(u);
                fa[u] = e;
                makeroot(v);
                fa[v] = e;
            } else {
                makeroot(u);
                access(v);
                splay(v);
                int w = mnv[v];
                if (tv[w] < t) {
                    cut(eU[w], w);
                    cut(w, eV[w]);
                    makeroot(u);
                    fa[u] = e;
                    makeroot(v);
                    fa[v] = e;
                }
            }
        } else if (c == 'm') {
            int u = readInt() + 1;
            int v = readInt() + 1;
            if (u == v) {
                writeLL(0);
            } else if (findroot(u) != findroot(v)) {
                writeLL(-1);
            } else {
                makeroot(u);
                access(v);
                splay(v);
                writeLL(sm[v]);
            }
        } else {
            int id = readInt();
            int l = readInt();
            int e = n + id + 1;
            access(e);
            splay(e);
            elen[e] = l;
            pushup(e);
        }
    }
    flushOut();
    return 0;
}
