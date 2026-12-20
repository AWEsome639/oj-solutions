#include <bits/stdc++.h>
using namespace std;

/* LCT based solution for P2387 (NOI2014 magic forest) */
static const int MAXN = 150005;
static const int MAXM = 150005;
static const int MAXV = MAXN + MAXM + 5;

static int ch[MAXV][2];
static int fa[MAXV];
static int revf[MAXV];
static long long val[MAXV];
static long long mxv[MAXV];
static int mxid[MAXV];
static int stk[MAXV];

static inline bool isroot(int x) {
    int f = fa[x];
    if (f == 0) return true;
    return ch[f][0] != x && ch[f][1] != x;
}

static inline void pushup(int x) {
    mxv[x] = val[x];
    mxid[x] = x;
    int l = ch[x][0];
    int r = ch[x][1];
    if (l != 0 && mxv[l] > mxv[x]) {
        mxv[x] = mxv[l];
        mxid[x] = mxid[l];
    }
    if (r != 0 && mxv[r] > mxv[x]) {
        mxv[x] = mxv[r];
        mxid[x] = mxid[r];
    }
}

static inline void pushrev(int x) {
    if (x == 0) return;
    int t = ch[x][0];
    ch[x][0] = ch[x][1];
    ch[x][1] = t;
    revf[x] ^= 1;
}

static inline void pushdown(int x) {
    if (revf[x]) {
        pushrev(ch[x][0]);
        pushrev(ch[x][1]);
        revf[x] = 0;
    }
}

static inline void rotate(int x) {
    int f = fa[x];
    int g = fa[f];
    int k = (ch[f][1] == x) ? 1 : 0;
    int y = ch[x][k ^ 1];
    if (!isroot(f)) {
        if (ch[g][0] == f) ch[g][0] = x;
        else ch[g][1] = x;
    }
    fa[x] = g;
    ch[x][k ^ 1] = f;
    fa[f] = x;
    ch[f][k] = y;
    if (y != 0) fa[y] = f;
    pushup(f);
    pushup(x);
}

static inline void splay(int x) {
    int top = 0;
    int y = x;
    stk[++top] = y;
    while (!isroot(y)) {
        y = fa[y];
        stk[++top] = y;
    }
    while (top > 0) {
        pushdown(stk[top]);
        --top;
    }
    while (!isroot(x)) {
        int f = fa[x];
        int g = fa[f];
        if (!isroot(f)) {
            if ((ch[f][0] == x) == (ch[g][0] == f)) rotate(f);
            else rotate(x);
        }
        rotate(x);
    }
}

static inline void access(int x) {
    int last = 0;
    int y = x;
    while (y != 0) {
        splay(y);
        ch[y][1] = last;
        pushup(y);
        last = y;
        y = fa[y];
    }
    splay(x);
}

static inline void makeroot(int x) {
    access(x);
    pushrev(x);
}

static int findroot(int x) {
    access(x);
    while (true) {
        pushdown(x);
        if (ch[x][0] == 0) break;
        x = ch[x][0];
    }
    splay(x);
    return x;
}

static inline void split(int x, int y) {
    makeroot(x);
    access(y);
}

static inline void link(int x, int y) {
    makeroot(x);
    fa[x] = y;
}

static inline void cut(int x, int y) {
    makeroot(x);
    access(y);
    if (ch[y][0] == x && ch[x][1] == 0) {
        ch[y][0] = 0;
        fa[x] = 0;
        pushup(y);
    }
}

struct Edge {
    int u, v;
    long long a, b;
};

static Edge E[MAXM];
static int ex[MAXM];
static int ey[MAXM];

static bool cmpEdge(const Edge &p, const Edge &q) {
    return p.a < q.a;
}

static char buf[1 << 22];
static int bufpos = 0;
static int buflen = 0;

static inline int gc() {
    if (bufpos >= buflen) {
        buflen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufpos = 0;
        if (buflen <= 0) return -1;
    }
    return (unsigned char)buf[bufpos++];
}

static inline long long readll() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (long long)(c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = (int)readll();
    int m = (int)readll();
    if (n <= 0) { printf("-1\n"); return 0; }
    if (n == 1) { printf("0\n"); return 0; }

    for (int i = 1; i <= m; ++i) {
        E[i].u = (int)readll();
        E[i].v = (int)readll();
        E[i].a = readll();
        E[i].b = readll();
    }

    sort(E + 1, E + m + 1, cmpEdge);

    for (int i = 1; i <= n; ++i) {
        val[i] = 0;
        mxv[i] = 0;
        mxid[i] = i;
    }

    long long ans = -1;

    for (int i = 1; i <= m; ++i) {
        int u = E[i].u;
        int v = E[i].v;
        long long a = E[i].a;
        long long b = E[i].b;
        int id = n + i;

        ex[i] = u;
        ey[i] = v;
        val[id] = b;
        mxv[id] = b;
        mxid[id] = id;

        if (u == v) continue;

        if (findroot(u) == findroot(v)) {
            split(u, v);
            if (mxv[v] > b) {
                int e = mxid[v];
                int ei = e - n;
                cut(e, ex[ei]);
                cut(e, ey[ei]);
                link(u, id);
                link(v, id);
            } else {
                /* tree unchanged: a is non-decreasing over the prefixes,
                   so an earlier prefix already covered this tree */
                continue;
            }
        } else {
            link(u, id);
            link(v, id);
        }

        if (findroot(1) == findroot(n)) {
            split(1, n);
            long long cur = a + mxv[n];
            if (ans < 0 || cur < ans) ans = cur;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
