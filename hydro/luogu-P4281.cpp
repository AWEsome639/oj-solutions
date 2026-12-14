#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500000 + 5;
static const int LOG = 20;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], ecnt;
int up[LOG][MAXN];
int dep[MAXN];
int que[MAXN];

inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

static char inbuf[1 << 20];
static int inpos = 0, inlen = 0;

inline int readInt() {
    int x = 0;
    char c;
    while (true) {
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen == 0) return 0;
        }
        c = inbuf[inpos++];
        if (c >= '0' && c <= '9') break;
    }
    x = c - '0';
    while (true) {
        if (inpos >= inlen) {
            inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
            inpos = 0;
            if (inlen == 0) break;
        }
        c = inbuf[inpos++];
        if (c < '0' || c > '9') break;
        x = x * 10 + (c - '0');
    }
    return x;
}

static char outbuf[1 << 20];
static int outpos = 0;

inline void flushOut() {
    if (outpos) {
        fwrite(outbuf, 1, outpos, stdout);
        outpos = 0;
    }
}

inline void writeChar(char c) {
    if (outpos == (int)sizeof(outbuf)) flushOut();
    outbuf[outpos++] = c;
}

inline void writeInt(int x) {
    char s[16];
    int len = 0;
    if (x == 0) {
        s[len++] = '0';
    } else {
        while (x > 0) {
            s[len++] = char('0' + x % 10);
            x /= 10;
        }
    }
    while (len > 0) writeChar(s[--len]);
}

inline int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        int tmp = u;
        u = v;
        v = tmp;
    }

    int diff = dep[u] - dep[v];
    for (int k = 0; diff; ++k, diff >>= 1) {
        if (diff & 1) u = up[k][u];
    }

    if (u == v) return u;

    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return up[0][u];
}

int main() {
    int n = readInt();
    int m = readInt();

    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 1; i < n; ++i) {
        int a = readInt();
        int b = readInt();
        addEdge(a, b);
        addEdge(b, a);
    }

    int qh = 0, qt = 0;
    up[0][1] = 1;
    dep[1] = 0;
    que[qt++] = 1;

    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == up[0][u]) continue;
            up[0][v] = u;
            dep[v] = dep[u] + 1;
            que[qt++] = v;
        }
    }

    for (int k = 1; k < LOG; ++k) {
        for (int v = 1; v <= n; ++v) {
            up[k][v] = up[k - 1][up[k - 1][v]];
        }
    }

    for (int i = 0; i < m; ++i) {
        int x = readInt();
        int y = readInt();
        int z = readInt();

        int a = lca(x, y);
        int b = lca(y, z);
        int c = lca(z, x);

        int p;
        if (a == b) p = c;
        else if (a == c) p = b;
        else p = a;

        int cost = dep[x] + dep[y] + dep[z] - dep[a] - dep[b] - dep[c];

        writeInt(p);
        writeChar(' ');
        writeInt(cost);
        writeChar('\n');
    }

    flushOut();
    return 0;
}
