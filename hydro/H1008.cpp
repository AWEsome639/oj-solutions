#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static const int LOG = 20;

int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt = 0;
int up[LOG][MAXN];
int dep[MAXN];
int stk[MAXN];

/* Fast input */
static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;
static inline int readChar() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

/* Fast output */
static char obuf[1 << 22];
static size_t opos = 0;
static inline void flushOut() {
    fwrite(obuf, 1, opos, stdout);
    opos = 0;
}
static inline void writeInt(int x) {
    char t[12];
    int l = 0;
    if (x == 0) t[l++] = '0';
    while (x > 0) { t[l++] = (char)('0' + x % 10); x /= 10; }
    if (opos + l + 2 > sizeof(obuf)) flushOut();
    while (l > 0) obuf[opos++] = t[--l];
    obuf[opos++] = '\n';
}

static inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

int main() {
    int n = readInt();
    int q = readInt();
    for (int i = 1; i <= n; i++) head[i] = -1;
    for (int i = 1; i < n; i++) {
        int u = readInt();
        int v = readInt();
        addEdge(u, v);
        addEdge(v, u);
    }

    /* Iterative DFS from root 1 to avoid recursion depth issues */
    int top = 0;
    up[0][1] = 0;
    dep[1] = 1;
    stk[top++] = 1;
    while (top > 0) {
        int v = stk[--top];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (u == up[0][v]) continue;
            up[0][u] = v;
            dep[u] = dep[v] + 1;
            stk[top++] = u;
        }
    }

    /* Build binary lifting table */
    for (int k = 1; k < LOG; k++) {
        const int *pre = up[k - 1];
        int *cur = up[k];
        for (int v = 1; v <= n; v++) cur[v] = pre[pre[v]];
    }

    /* Answer queries */
    for (int i = 0; i < q; i++) {
        int x = readInt();
        int y = readInt();
        if (dep[x] < dep[y]) { int tmp = x; x = y; y = tmp; }
        int d = dep[x] - dep[y];
        for (int k = 0; k < LOG; k++) {
            if ((d >> k) & 1) x = up[k][x];
        }
        if (x == y) {
            writeInt(x);
            continue;
        }
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][x] != up[k][y]) {
                x = up[k][x];
                y = up[k][y];
            }
        }
        writeInt(up[0][x]);
    }
    flushOut();
    return 0;
}
