#include <bits/stdc++.h>
using namespace std;

static const int FSBUF = 1 << 20;
static char fsbuf[FSBUF];
static int fspos = 0, fslen = 0;
static inline int fsRead() {
    if (fspos >= fslen) {
        fslen = (int)fread(fsbuf, 1, FSBUF, stdin);
        fspos = 0;
        if (fslen <= 0) return -1;
    }
    return fsbuf[fspos++];
}
static inline long long fsLL() {
    int c;
    do { c = fsRead(); if (c == -1) return 0; } while (c <= ' ');
    int sgn = 1;
    if (c == '-') { sgn = -1; c = fsRead(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = fsRead(); }
    return v * sgn;
}
static inline int fsInt() { return (int)fsLL(); }

const int MAXN = 250005;
const int LOG = 19;
const long long INFLL = (1LL << 60);

struct Bund {
    long long mn, mx, up, down;
};

static inline Bund emptyB() { return Bund{INFLL, -INFLL, 0, 0}; }
static inline Bund singleB(long long v) { return Bund{v, v, 0, 0}; }
static inline bool isEmpty(const Bund &A) { return A.mn > A.mx; }

Bund mergeB(const Bund &A, const Bund &B) {
    if (isEmpty(A)) return B;
    if (isEmpty(B)) return A;
    Bund C;
    C.mn = min(A.mn, B.mn);
    C.mx = max(A.mx, B.mx);
    C.up = max(A.up, B.up);
    C.up = max(C.up, B.mx - A.mn);
    C.down = max(A.down, B.down);
    C.down = max(C.down, A.mx - B.mn);
    return C;
}

int n, m;
vector<int> g[MAXN];
long long pr[MAXN];
int dep[MAXN];
int par[LOG][MAXN];
Bund bun[LOG][MAXN];

void buildTree() {
    vector<int> order;
    order.reserve(n);
    order.push_back(1);
    dep[1] = 0;
    par[0][1] = 0;
    bun[0][1] = singleB(pr[1]);
    for (size_t qi = 0; qi < order.size(); qi++) {
        int u = order[qi];
        for (int v : g[u]) {
            if (v == par[0][u]) continue;
            par[0][v] = u;
            dep[v] = dep[u] + 1;
            bun[0][v] = mergeB(singleB(pr[v]), singleB(pr[u]));
            order.push_back(v);
        }
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int j = 0; j < LOG; j++) if (diff >> j & 1) u = par[j][u];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--) {
        if (par[j][u] != par[j][v]) {
            u = par[j][u];
            v = par[j][v];
        }
    }
    return par[0][u];
}

Bund liftTo(int u, int target) {
    Bund res = emptyB();
    int diff = dep[u] - dep[target];
    for (int j = 0; j < LOG; j++) {
        if (diff >> j & 1) {
            res = mergeB(res, bun[j][u]);
            u = par[j][u];
        }
    }
    return res;
}

int main() {
    n = fsInt();
    if (n == 0) return 0;
    for (int i = 1; i <= n; i++) pr[i] = fsLL();
    for (int i = 1; i < n; i++) {
        int x = fsInt(), y = fsInt();
        g[x].push_back(y);
        g[y].push_back(x);
    }
    buildTree();
    for (int j = 1; j < LOG; j++) {
        for (int u = 1; u <= n; u++) {
            int mid = par[j - 1][u];
            par[j][u] = par[j - 1][mid];
            if (mid == 0) bun[j][u] = bun[j - 1][u];
            else bun[j][u] = mergeB(bun[j - 1][u], bun[j - 1][mid]);
        }
    }
    m = fsInt();
    while (m--) {
        int x = fsInt(), y = fsInt();
        int l = lca(x, y);
        Bund bx = liftTo(x, l);
        Bund by = liftTo(y, l);
        if (!isEmpty(by)) swap(by.up, by.down);
        Bund all = mergeB(bx, by);
        printf("%lld\n", max(0LL, all.up));
    }
    return 0;
}
