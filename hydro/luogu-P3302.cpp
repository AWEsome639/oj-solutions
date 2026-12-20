#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 80010;
static const int MAXLOG = 18;
static const int MAXE = 400010;

int n, m, q;
int rk[MAXN], sv[MAXN], sn;

int head[MAXN], nxt[MAXE], eto[MAXE], ecnt;

int fa[MAXN][MAXLOG], dep[MAXN];
int dsu[MAXN], dsz[MAXN];
int proot[MAXN];
bool done[MAXN];
int visToken[MAXN], curToken;
int que[MAXN];

int *lc, *rc, *pcnt;
int tot;

static inline void addEdge(int u, int v) {
    ++ecnt;
    eto[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int findRoot(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

int update(int prev, int l, int r, int pos) {
    int cur = ++tot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    pcnt[cur] = pcnt[prev] + 1;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = update(lc[prev], l, mid, pos);
    else rc[cur] = update(rc[prev], mid + 1, r, pos);
    return cur;
}

int kth(int u, int v, int w, int fw, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int leftCnt = pcnt[lc[u]] + pcnt[lc[v]] - pcnt[lc[w]] - pcnt[lc[fw]];
    if (k <= leftCnt) return kth(lc[u], lc[v], lc[w], lc[fw], l, mid, k);
    return kth(rc[u], rc[v], rc[w], rc[fw], mid + 1, r, k - leftCnt);
}

int lcaOf(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; j < MAXLOG; ++j)
        if ((d >> j) & 1) u = fa[u][j];
    if (u == v) return u;
    for (int j = MAXLOG - 1; j >= 0; --j)
        if (fa[u][j] != fa[v][j]) {
            u = fa[u][j];
            v = fa[v][j];
        }
    return fa[u][0];
}

// Re-root the smaller component at s and attach s under par.
void rebuild(int s, int par) {
    ++curToken;
    int h = 0, t = 0;
    que[t++] = s;
    visToken[s] = curToken;
    fa[s][0] = par;
    dep[s] = dep[par] + 1;
    while (h < t) {
        int u = que[h++];
        done[u] = true;
        for (int j = 1; j < MAXLOG; ++j) fa[u][j] = fa[fa[u][j - 1]][j - 1];
        proot[u] = update(proot[fa[u][0]], 1, sn, rk[u]);
        for (int e = head[u]; e; e = nxt[e]) {
            int w = eto[e];
            if (w == fa[u][0] || visToken[w] == curToken) continue;
            visToken[w] = curToken;
            fa[w][0] = u;
            dep[w] = dep[u] + 1;
            que[t++] = w;
        }
    }
}

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x * sign;
}

static inline char readOp() {
    int c = gc();
    while (c != 'Q' && c != 'L') {
        if (c == -1) return 'Q';
        c = gc();
    }
    return (char)c;
}

static char obuf[1 << 16];
static int opos = 0;

static inline void writeInt(int x) {
    char tmp[16];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) {
        obuf[opos++] = tmp[--t];
        if (opos == (int)sizeof(obuf)) {
            fwrite(obuf, 1, opos, stdout);
            opos = 0;
        }
    }
    obuf[opos++] = '\n';
    if (opos == (int)sizeof(obuf)) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
}

int main() {
    int tc = readInt();
    (void)tc;

    n = readInt();
    m = readInt();
    q = readInt();

    for (int i = 1; i <= n; ++i) {
        rk[i] = readInt();
        sv[i] = rk[i];
    }
    sort(sv + 1, sv + n + 1);
    sn = (int)(unique(sv + 1, sv + n + 1) - (sv + 1));
    for (int i = 1; i <= n; ++i)
        rk[i] = (int)(lower_bound(sv + 1, sv + sn + 1, rk[i]) - sv);

    int maxNode = n * 200 + 1000;
    lc = new int[maxNode]();
    rc = new int[maxNode]();
    pcnt = new int[maxNode]();
    tot = 0;

    for (int i = 1; i <= n; ++i) {
        dsu[i] = i;
        dsz[i] = 1;
    }

    for (int i = 1; i <= m; ++i) {
        int x = readInt();
        int y = readInt();
        addEdge(x, y);
        addEdge(y, x);
        int a = findRoot(x);
        int b = findRoot(y);
        if (a != b) {
            if (dsz[a] < dsz[b]) swap(a, b);
            dsu[b] = a;
            dsz[a] += dsz[b];
        }
    }

    dep[0] = -1;
    for (int i = 1; i <= n; ++i)
        if (!done[i]) rebuild(i, 0);

    int lastans = 0;

    for (int i = 0; i < q; ++i) {
        char op = readOp();
        if (op == 'Q') {
            int x = readInt() ^ lastans;
            int y = readInt() ^ lastans;
            int k = readInt() ^ lastans;
            int w = lcaOf(x, y);
            int id = kth(proot[x], proot[y], proot[w], proot[fa[w][0]], 1, sn, k);
            lastans = sv[id];
            writeInt(lastans);
        } else {
            int x = readInt() ^ lastans;
            int y = readInt() ^ lastans;
            int a = findRoot(x);
            int b = findRoot(y);
            if (a != b) {
                if (dsz[a] > dsz[b]) {
                    swap(a, b);
                    swap(x, y);
                }
                addEdge(x, y);
                addEdge(y, x);
                dsu[a] = b;
                dsz[b] += dsz[a];
                rebuild(x, y);
            }
        }
    }

    if (opos > 0) fwrite(obuf, 1, opos, stdout);
    return 0;
}
