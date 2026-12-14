#include <bits/stdc++.h>

// Luogu P3379 - lowest common ancestor, binary lifting
// N, M <= 5e5: iterative BFS preprocessing avoids stack overflow

static const int MAXN = 500005;
static const int LOGN = 20;

// adjacency stored as forward-star arrays
static int head[MAXN];
static int nxt[2 * MAXN];
static int to[2 * MAXN];
static int ecnt = 0;

static int depthArr[MAXN];
static int up[MAXN][LOGN];
static int que[MAXN];
static int order[MAXN];

static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return true;
}

static char obuf[1 << 20];
static int olen = 0;

static inline void flushOut() {
    if (olen > 0) {
        fwrite(obuf, 1, (size_t)olen, stdout);
        olen = 0;
    }
}

static inline void writeInt(int x) {
    if (olen > (1 << 20) - 16) flushOut();
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) {
        tmp[t++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (t > 0) obuf[olen++] = tmp[--t];
    obuf[olen++] = '\n';
}

static inline int lca(int a, int b) {
    if (depthArr[a] < depthArr[b]) {
        int t = a; a = b; b = t;
    }
    // lift a to the depth of b
    int d = depthArr[a] - depthArr[b];
    for (int k = 0; k < LOGN; ++k) {
        if ((d >> k) & 1) a = up[a][k];
    }
    if (a == b) return a;
    // lift both while their ancestors differ
    for (int k = LOGN - 1; k >= 0; --k) {
        if (up[a][k] != up[b][k]) {
            a = up[a][k];
            b = up[b][k];
        }
    }
    return up[a][0];
}

int main() {
    int n, m, s;
    if (!readInt(n)) return 0;
    readInt(m);
    readInt(s);

    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        readInt(x);
        readInt(y);
        ++ecnt; to[ecnt] = y; nxt[ecnt] = head[x]; head[x] = ecnt;
        ++ecnt; to[ecnt] = x; nxt[ecnt] = head[y]; head[y] = ecnt;
    }

    // BFS from the root: depth, direct parent, and a BFS order
    int qh = 0, qt = 0, cnt = 0;
    depthArr[s] = 0;
    for (int k = 0; k < LOGN; ++k) up[s][k] = s;
    que[qt++] = s;
    order[cnt++] = s;
    while (qh < qt) {
        int v = que[qh++];
        for (int e = head[v]; e != 0; e = nxt[e]) {
            int u = to[e];
            if (u == up[v][0]) continue;   // skip the parent
            depthArr[u] = depthArr[v] + 1;
            up[u][0] = v;
            que[qt++] = u;
            order[cnt++] = u;
        }
    }

    // fill higher ancestors in BFS order, so parents come first
    for (int i = 1; i < cnt; ++i) {
        int v = order[i];
        for (int k = 1; k < LOGN; ++k) {
            up[v][k] = up[up[v][k - 1]][k - 1];
        }
    }

    for (int i = 0; i < m; ++i) {
        int a, b;
        readInt(a);
        readInt(b);
        writeInt(lca(a, b));
    }
    flushOut();
    return 0;
}
