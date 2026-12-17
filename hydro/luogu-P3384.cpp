#include <bits/stdc++.h>
using namespace std;

/* Tree chain decomposition + segment tree with lazy add and range sum.
   Operations:
     1 x y z : add z on the path x-y
     2 x y   : sum on the path x-y
     3 x z   : add z on the subtree of x
     4 x     : sum on the subtree of x
   All answers are taken modulo P. */

static const int MAXN = 100005;
static const int MAXE = MAXN * 2;

int N, M, R;
long long P;

int eHead[MAXN], eNext[MAXE], eTo[MAXE], eCnt;

long long val[MAXN];

int parNode[MAXN], depNode[MAXN], szNode[MAXN], heavySon[MAXN];
int topChain[MAXN], dfn[MAXN], rk[MAXN];

long long segSum[MAXN * 4], segTag[MAXN * 4];

/* ---------- input reader ---------- */
static char bufIn[1 << 23];
static int bufLen = 0, bufPos = 0;

static inline int readByte(void) {
    if (bufPos == bufLen) {
        bufLen = (int)fread(bufIn, 1, sizeof(bufIn), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return bufIn[bufPos++];
}

static long long readInt(void) {
    int c = readByte();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readByte();
    int sign = 1;
    if (c == '-') { sign = -1; c = readByte(); }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readByte();
    }
    return x * sign;
}

/* ---------- graph ---------- */
static void addEdge(int u, int v) {
    ++eCnt;
    eTo[eCnt] = v;
    eNext[eCnt] = eHead[u];
    eHead[u] = eCnt;
}

/* ---------- segment tree ---------- */
static inline void pullUp(int o) {
    segSum[o] = (segSum[o << 1] + segSum[o << 1 | 1]) % P;
}

static inline void applyTag(int o, int l, int r, long long v) {
    segSum[o] = (segSum[o] + v * ((long long)(r - l + 1) % P)) % P;
    segTag[o] = (segTag[o] + v) % P;
}

static void pushDown(int o, int l, int r) {
    if (segTag[o] == 0) return;
    int mid = (l + r) >> 1;
    applyTag(o << 1, l, mid, segTag[o]);
    applyTag(o << 1 | 1, mid + 1, r, segTag[o]);
    segTag[o] = 0;
}

static void buildSeg(int o, int l, int r) {
    if (l == r) {
        segSum[o] = val[rk[l]] % P;
        return;
    }
    int mid = (l + r) >> 1;
    buildSeg(o << 1, l, mid);
    buildSeg(o << 1 | 1, mid + 1, r);
    pullUp(o);
}

static void addRange(int o, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
        applyTag(o, l, r, v);
        return;
    }
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) addRange(o << 1, l, mid, ql, qr, v);
    if (qr > mid) addRange(o << 1 | 1, mid + 1, r, ql, qr, v);
    pullUp(o);
}

static long long queryRange(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segSum[o];
    pushDown(o, l, r);
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += queryRange(o << 1, l, mid, ql, qr);
    if (qr > mid) res += queryRange(o << 1 | 1, mid + 1, r, ql, qr);
    return res % P;
}

/* ---------- tree chain decomposition, iterative to avoid deep recursion ---------- */
static int stackBuf[MAXN];

static void buildHld(void) {
    int sp = 0;
    parNode[R] = 0;
    depNode[R] = 1;
    stackBuf[sp++] = R;
    int orderCnt = 0;
    static int ord[MAXN];
    while (sp > 0) {
        int u = stackBuf[--sp];
        ord[orderCnt++] = u;
        for (int e = eHead[u]; e; e = eNext[e]) {
            int v = eTo[e];
            if (v == parNode[u]) continue;
            parNode[v] = u;
            depNode[v] = depNode[u] + 1;
            stackBuf[sp++] = v;
        }
    }
    for (int i = 1; i <= N; ++i) {
        szNode[i] = 1;
        heavySon[i] = 0;
    }
    for (int i = orderCnt - 1; i >= 0; --i) {
        int u = ord[i];
        int bestSize = 0;
        for (int e = eHead[u]; e; e = eNext[e]) {
            int v = eTo[e];
            if (v == parNode[u]) continue;
            szNode[u] += szNode[v];
            if (szNode[v] > bestSize) {
                bestSize = szNode[v];
                heavySon[u] = v;
            }
        }
    }
    int cur = 0;
    sp = 0;
    topChain[R] = R;
    stackBuf[sp++] = R;
    while (sp > 0) {
        int u = stackBuf[--sp];
        dfn[u] = ++cur;
        rk[cur] = u;
        for (int e = eHead[u]; e; e = eNext[e]) {
            int v = eTo[e];
            if (v == parNode[u] || v == heavySon[u]) continue;
            topChain[v] = v;
            stackBuf[sp++] = v;
        }
        if (heavySon[u]) {
            int v = heavySon[u];
            topChain[v] = topChain[u];
            stackBuf[sp++] = v;
        }
    }
}

/* ---------- path helpers ---------- */
static void pathAdd(int x, int y, long long z) {
    while (topChain[x] != topChain[y]) {
        if (depNode[topChain[x]] < depNode[topChain[y]]) swap(x, y);
        addRange(1, 1, N, dfn[topChain[x]], dfn[x], z);
        x = parNode[topChain[x]];
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    addRange(1, 1, N, dfn[x], dfn[y], z);
}

static long long pathQuery(int x, int y) {
    long long res = 0;
    while (topChain[x] != topChain[y]) {
        if (depNode[topChain[x]] < depNode[topChain[y]]) swap(x, y);
        res += queryRange(1, 1, N, dfn[topChain[x]], dfn[x]);
        res %= P;
        x = parNode[topChain[x]];
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    res += queryRange(1, 1, N, dfn[x], dfn[y]);
    return res % P;
}

int main(void) {
    N = (int)readInt();
    M = (int)readInt();
    R = (int)readInt();
    P = readInt();

    for (int i = 1; i <= N; ++i) {
        long long x = readInt();
        val[i] = ((x % P) + P) % P;
    }
    for (int i = 1; i < N; ++i) {
        int u = (int)readInt();
        int v = (int)readInt();
        addEdge(u, v);
        addEdge(v, u);
    }

    buildHld();
    buildSeg(1, 1, N);

    for (int i = 0; i < M; ++i) {
        int op = (int)readInt();
        if (op == 1) {
            int x = (int)readInt();
            int y = (int)readInt();
            long long z = ((readInt() % P) + P) % P;
            pathAdd(x, y, z);
        } else if (op == 2) {
            int x = (int)readInt();
            int y = (int)readInt();
            printf("%lld\n", pathQuery(x, y));
        } else if (op == 3) {
            int x = (int)readInt();
            long long z = ((readInt() % P) + P) % P;
            addRange(1, 1, N, dfn[x], dfn[x] + szNode[x] - 1, z);
        } else {
            int x = (int)readInt();
            printf("%lld\n", queryRange(1, 1, N, dfn[x], dfn[x] + szNode[x] - 1));
        }
    }
    return 0;
}
