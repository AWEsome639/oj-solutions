#include <bits/stdc++.h>
using namespace std;

/*
  Offline solution.

  Key idea: process the operations once to build a "merge tree".
  Every initial node i is a leaf. Whenever two components merge, we create
  a new node whose two children are the roots of the two component trees.
  Then the set of vertices of a component at any moment is exactly the set of
  leaves of some node of this tree, which is a contiguous range in DFS order.

  After that every operation becomes:
    A1 x v  -> point add on leaf x
    A2 x v  -> range add on the subtree of the component node
    A3 v    -> global offset
    F1 x    -> point value
    F2 x    -> range maximum on the subtree of the component node
    F3      -> global maximum
  A lazy segment tree over the DFS leaf order handles all of them.
*/

const int MAXN = 300005;
const int MAXT = 700005;

int n, q;
int a[MAXN];

int par[MAXT];            /* dsu parent, ids of dsu representatives are merge tree nodes */
int lc[MAXT], rc[MAXT];   /* children of an internal merge tree node */
int lo[MAXT], hi[MAXT];   /* leaf range of a subtree */
int posOf[MAXN];          /* dfs position of a leaf */

int opType[MAXN];
int opA[MAXN], opB[MAXN];

int segMax[MAXN * 4];
int segLazy[MAXN * 4];
int initVal[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(v * sign);
    return true;
}

static inline int readWord(char *s) {
    int c = gc();
    while (c == ' ' || c == '\n' || c == '\r' || c == '\t') c = gc();
    int len = 0;
    while (c != -1 && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        s[len++] = (char)c;
        c = gc();
    }
    s[len] = '\0';
    return len;
}

static int findRoot(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) {
        int t = par[x];
        par[x] = r;
        x = t;
    }
    return r;
}

static void build(int node, int l, int r) {
    segLazy[node] = 0;
    if (l == r) {
        segMax[node] = initVal[l];
        return;
    }
    int m = (l + r) >> 1;
    build(node << 1, l, m);
    build(node << 1 | 1, m + 1, r);
    segMax[node] = segMax[node << 1] > segMax[node << 1 | 1] ? segMax[node << 1] : segMax[node << 1 | 1];
}

static inline void pushDown(int node) {
    int d = segLazy[node];
    if (d) {
        segMax[node << 1] += d;
        segLazy[node << 1] += d;
        segMax[node << 1 | 1] += d;
        segLazy[node << 1 | 1] += d;
        segLazy[node] = 0;
    }
}

static void update(int node, int l, int r, int ql, int qr, int v) {
    if (ql <= l && r <= qr) {
        segMax[node] += v;
        segLazy[node] += v;
        return;
    }
    pushDown(node);
    int m = (l + r) >> 1;
    if (ql <= m) update(node << 1, l, m, ql, qr, v);
    if (qr > m) update(node << 1 | 1, m + 1, r, ql, qr, v);
    segMax[node] = segMax[node << 1] > segMax[node << 1 | 1] ? segMax[node << 1] : segMax[node << 1 | 1];
}

static int queryMax(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return segMax[node];
    pushDown(node);
    int m = (l + r) >> 1;
    int res = -2100000000;
    if (ql <= m) res = queryMax(node << 1, l, m, ql, qr);
    if (qr > m) {
        int t = queryMax(node << 1 | 1, m + 1, r, ql, qr);
        if (t > res) res = t;
    }
    return res;
}

int main() {
    if (!readInt(n)) return 0;
    for (int i = 1; i <= n; i++) readInt(a[i]);
    readInt(q);

    for (int i = 1; i <= n; i++) par[i] = i;
    int tot = n;

    char w[8];
    for (int i = 0; i < q; i++) {
        readWord(w);
        if (w[0] == 'U') {
            int x, y;
            readInt(x); readInt(y);
            int rx = findRoot(x), ry = findRoot(y);
            if (rx != ry) {
                ++tot;
                lc[tot] = rx;
                rc[tot] = ry;
                par[tot] = tot;
                par[rx] = tot;
                par[ry] = tot;
            }
            opType[i] = 1;
            opA[i] = x; opB[i] = y;
        } else if (w[0] == 'A') {
            if (w[1] == '1') {
                int x, v;
                readInt(x); readInt(v);
                opType[i] = 2;
                opA[i] = x; opB[i] = v;
            } else if (w[1] == '2') {
                int x, v;
                readInt(x); readInt(v);
                opType[i] = 3;
                opA[i] = findRoot(x); opB[i] = v;
            } else {
                int v;
                readInt(v);
                opType[i] = 4;
                opA[i] = v;
            }
        } else {
            if (w[1] == '1') {
                int x;
                readInt(x);
                opType[i] = 5;
                opA[i] = x;
            } else if (w[1] == '2') {
                int x;
                readInt(x);
                opType[i] = 6;
                opA[i] = findRoot(x);
            } else {
                opType[i] = 7;
            }
        }
    }

    /* iterative DFS over the merge forest, leaves get positions 1..n */
    int cnt = 0;
    vector<int> stk;
    stk.reserve(2 * (size_t)tot + 10);
    for (int r = 1; r <= tot; r++) {
        if (par[r] != r) continue;
        stk.clear();
        stk.push_back(r);
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            if (u > 0) {
                if (u <= n) {
                    ++cnt;
                    posOf[u] = cnt;
                    lo[u] = hi[u] = cnt;
                    initVal[cnt] = a[u];
                } else {
                    stk.push_back(-u);
                    stk.push_back(rc[u]);
                    stk.push_back(lc[u]);
                }
            } else {
                u = -u;
                lo[u] = lo[lc[u]];
                hi[u] = hi[rc[u]];
            }
        }
    }

    build(1, 1, n);

    int globalAdd = 0;
    string out;
    out.reserve((size_t)q * 8 + 16);

    for (int i = 0; i < q; i++) {
        int t = opType[i];
        if (t == 2) {
            int p = posOf[opA[i]];
            update(1, 1, n, p, p, opB[i]);
        } else if (t == 3) {
            int z = opA[i];
            update(1, 1, n, lo[z], hi[z], opB[i]);
        } else if (t == 4) {
            globalAdd += opA[i];
        } else if (t == 5) {
            int p = posOf[opA[i]];
            int v = queryMax(1, 1, n, p, p) + globalAdd;
            char buf[16];
            int len = 0;
            if (v < 0) { out.push_back('-'); v = -v; }
            do { buf[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            while (len) out.push_back(buf[--len]);
            out.push_back('\n');
        } else if (t == 6) {
            int z = opA[i];
            int v = queryMax(1, 1, n, lo[z], hi[z]) + globalAdd;
            char buf[16];
            int len = 0;
            if (v < 0) { out.push_back('-'); v = -v; }
            do { buf[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            while (len) out.push_back(buf[--len]);
            out.push_back('\n');
        } else if (t == 7) {
            int v = queryMax(1, 1, n, 1, n) + globalAdd;
            char buf[16];
            int len = 0;
            if (v < 0) { out.push_back('-'); v = -v; }
            do { buf[len++] = (char)('0' + v % 10); v /= 10; } while (v);
            while (len) out.push_back(buf[--len]);
            out.push_back('\n');
        }
    }

    fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
