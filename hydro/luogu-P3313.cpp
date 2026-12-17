#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int MAXC = 100005;
static const int MAXNODE = 4200005;

int n, q;
int w[MAXN], c[MAXN];

int head[MAXN], eto[MAXN << 1], enxt[MAXN << 1], ecnt;

inline void addEdge(int u, int v) {
    eto[++ecnt] = v;
    enxt[ecnt] = head[u];
    head[u] = ecnt;
}

int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN], top[MAXN], dfn[MAXN];

void buildHLD() {
    int order[MAXN];
    int stk[MAXN];
    int oc = 0, sp = 0;

    par[1] = 0;
    dep[1] = 0;
    stk[sp++] = 1;

    while (sp > 0) {
        int u = stk[--sp];
        order[oc++] = u;
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            stk[sp++] = v;
        }
    }

    for (int i = 1; i <= n; ++i) {
        sz[i] = 1;
        heavy[i] = 0;
    }

    for (int i = oc - 1; i >= 0; --i) {
        int u = order[i];
        int best = 0, bestSize = 0;
        for (int e = head[u]; e; e = enxt[e]) {
            int v = eto[e];
            if (v == par[u]) continue;
            sz[u] += sz[v];
            if (sz[v] > bestSize) {
                bestSize = sz[v];
                best = v;
            }
        }
        heavy[u] = best;
    }

    int sn[MAXN], stp[MAXN];
    int ssp = 0;
    sn[ssp] = 1;
    stp[ssp] = 1;
    ++ssp;

    int timer = 0;
    while (ssp > 0) {
        --ssp;
        int u = sn[ssp];
        int tp = stp[ssp];
        int cur = u;

        while (cur != 0) {
            top[cur] = tp;
            dfn[cur] = ++timer;

            for (int e = head[cur]; e; e = enxt[e]) {
                int v = eto[e];
                if (v == par[cur] || v == heavy[cur]) continue;
                sn[ssp] = v;
                stp[ssp] = v;
                ++ssp;
            }

            cur = heavy[cur];
        }
    }
}

int lc[MAXNODE], rc[MAXNODE], mxv[MAXNODE];
long long sm[MAXNODE];
int tot;
int root[MAXC];

inline int newNode() {
    ++tot;
    lc[tot] = rc[tot] = 0;
    mxv[tot] = 0;
    sm[tot] = 0;
    return tot;
}

int update(int p, int l, int r, int pos, int val) {
    if (p == 0) {
        if (val == 0) return 0;
        p = newNode();
    }

    if (l == r) {
        mxv[p] = val;
        sm[p] = val;
        return p;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid) {
        lc[p] = update(lc[p], l, mid, pos, val);
    } else {
        rc[p] = update(rc[p], mid + 1, r, pos, val);
    }

    int a = lc[p] ? mxv[lc[p]] : 0;
    int b = rc[p] ? mxv[rc[p]] : 0;
    mxv[p] = a > b ? a : b;

    long long s1 = lc[p] ? sm[lc[p]] : 0;
    long long s2 = rc[p] ? sm[rc[p]] : 0;
    sm[p] = s1 + s2;

    return p;
}

void query(int p, int l, int r, int ql, int qr, long long &sum, int &mx) {
    if (p == 0 || ql > r || qr < l) return;

    if (ql <= l && r <= qr) {
        sum += sm[p];
        if (mxv[p] > mx) mx = mxv[p];
        return;
    }

    int mid = (l + r) >> 1;

    if (ql <= mid) {
        query(lc[p], l, mid, ql, qr, sum, mx);
    }
    if (qr > mid) {
        query(rc[p], mid + 1, r, ql, qr, sum, mx);
    }
}

long long pathSum(int u, int v, int col) {
    long long res = 0;

    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);

        long long s = 0;
        int m = 0;
        query(root[col], 1, n, dfn[top[u]], dfn[u], s, m);
        res += s;

        u = par[top[u]];
    }

    if (dep[u] > dep[v]) swap(u, v);

    long long s = 0;
    int m = 0;
    query(root[col], 1, n, dfn[u], dfn[v], s, m);
    res += s;

    return res;
}

int pathMax(int u, int v, int col) {
    int res = 0;

    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);

        long long s = 0;
        int m = 0;
        query(root[col], 1, n, dfn[top[u]], dfn[u], s, m);
        if (m > res) res = m;

        u = par[top[u]];
    }

    if (dep[u] > dep[v]) swap(u, v);

    long long s = 0;
    int m = 0;
    query(root[col], 1, n, dfn[u], dfn[v], s, m);
    if (m > res) res = m;

    return res;
}

char ibuf[1 << 20];
int ilen = 0, ipos = 0;

inline char gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return 0;
    }
    return ibuf[ipos++];
}

inline int readInt() {
    char ch = gc();

    while (ch < '0' || ch > '9') {
        if (ch == 0) return 0;
        ch = gc();
    }

    int x = 0;
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + (ch - '0');
        ch = gc();
    }

    return x;
}

inline void readOp(char *s) {
    char ch = gc();

    while (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t') {
        ch = gc();
    }

    s[0] = ch;
    s[1] = gc();
    s[2] = 0;
}

char obuf[1 << 20];
int olen = 0;

inline void flushOut() {
    if (olen > 0) {
        fwrite(obuf, 1, olen, stdout);
        olen = 0;
    }
}

inline void writeLongLong(long long x) {
    if (x == 0) {
        obuf[olen++] = '0';
    } else {
        char tmp[24];
        int t = 0;

        while (x > 0) {
            tmp[t++] = (char)('0' + (x % 10));
            x /= 10;
        }

        while (t > 0) {
            obuf[olen++] = tmp[--t];
        }
    }

    obuf[olen++] = '\n';

    if (olen > (1 << 20) - 32) {
        flushOut();
    }
}

inline void writeInt(int x) {
    writeLongLong((long long)x);
}

int main() {
    n = readInt();
    q = readInt();

    for (int i = 1; i <= n; ++i) {
        w[i] = readInt();
        c[i] = readInt();
    }

    for (int i = 1; i < n; ++i) {
        int x = readInt();
        int y = readInt();
        addEdge(x, y);
        addEdge(y, x);
    }

    buildHLD();

    for (int i = 1; i <= n; ++i) {
        int col = c[i];
        root[col] = update(root[col], 1, n, dfn[i], w[i]);
    }

    char op[3];

    for (int i = 0; i < q; ++i) {
        readOp(op);

        int x = readInt();
        int y = readInt();

        if (op[0] == 'C' && op[1] == 'C') {
            int nc = y;

            if (c[x] != nc) {
                int old = c[x];

                root[old] = update(root[old], 1, n, dfn[x], 0);
                c[x] = nc;
                root[nc] = update(root[nc], 1, n, dfn[x], w[x]);
            }
        } else if (op[0] == 'C' && op[1] == 'W') {
            w[x] = y;
            root[c[x]] = update(root[c[x]], 1, n, dfn[x], y);
        } else if (op[0] == 'Q' && op[1] == 'S') {
            long long ans = pathSum(x, y, c[x]);
            writeLongLong(ans);
        } else {
            int ans = pathMax(x, y, c[x]);
            writeInt(ans);
        }
    }

    flushOut();
    return 0;
}
