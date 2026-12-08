// LOJ 2125 - "HAOI2015" Tree Operations  (standard IO, no freopen)
//
// Three operations on a rooted tree (root = 1), weights can be negative:
//   1 x a : val[x] += a
//   2 x a : val[y] += a for every y in subtree(x)
//   3 x   : print sum of val on the path root..x
//
// ---------------------------------------------------------------------------
// DERIVATION (why two Fenwick trees are enough)
// ---------------------------------------------------------------------------
// Let dep[z] = (number of edges root..z) + 1, so dep[root] = 1.
// Let base[z] = initial sum of weights on path root..z (computed once by DFS).
// Every operation is turned into a RANGE ADD on the *answer array*
//     ans[z] = (current sum of weights on path root..z).
// subtree(x) is a contiguous range of the DFS preorder: [dfn, dfn+sz-1].
//
// Op 1 (x,a): weight of x grows by a.  x lies on path root..z iff x is an
//   ancestor of z iff z in subtree(x).  So ans[z] += a over subtree(x):
//   constant term +a, coefficient of dep += 0.
//
// Op 2 (x,a): every y in subtree(x) grows by a.  For a fixed z, exactly the
//   ancestors y of z that sit inside subtree(x) contribute.  If
//   z in subtree(x), those y are exactly the vertices of the path x..z, which
//   has dep[z]-dep[x]+1 vertices.  If z is outside subtree(x), none of them
//   contributes (an ancestor of z outside subtree(x) is not in subtree(x)).
//   Hence for z in subtree(x):
//       ans[z] += a*(dep[z]-dep[x]+1) = a*dep[z] + a*(1-dep[x]),
//   i.e. coefficient of dep += a, constant term += a*(1-dep[x]),
//   and BOTH are constants on the range subtree(x).
//
// So keep two difference/Fenwick arrays: bit0 for the constant term, bit1 for
// the coefficient of dep, both with range-add + point-query.  Then
//   ans[x] = base[x] + query(bit1, dfn[x])*dep[x] + query(bit0, dfn[x]).
//
// Complexity: O((N+M) log N) time, O(N) memory.
//
// BOUNDS (no clamping is ever needed): a node weight is at most
//   1e6 (initial) + 1e5 * 1e6 (all ops) = 1.0000001e11, a path has at most 1e5
//   nodes, so ans <= 1e16.  The intermediate quantities
//   query(bit1,dfn)*dep <= 1e11 * 1e5 = 1e16 and query(bit0,dfn) <= 1e16 also
//   fit in signed 64-bit (max 9.2e18); they may cancel to a small value.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

static const int MAXN = 100000 + 16;

static int n, m;
static long long val[MAXN];

// ---- forward-star adjacency (undirected) ----
static int head[MAXN], enxt[2 * MAXN], eto[2 * MAXN], ecnt = 0;

static void addEdge(int u, int v) {
    ++ecnt;
    eto[ecnt] = v;
    enxt[ecnt] = head[u];
    head[u] = ecnt;
}

// ---- DFS data ----
static int dfn[MAXN];   // preorder index, 1..n
static int sz[MAXN];    // subtree size
static int dep[MAXN];   // root depth = 1
static int par[MAXN];
static long long base[MAXN];  // base[z] = initial path sum root..z

static int stk[MAXN];   // iterative DFS: explicit vertex stack (no recursion,
                        // a 1e5-long chain would otherwise overflow the stack)
static int iter[MAXN];  // per-vertex adjacency cursor

static void buildDfs(void) {
    int top = 0;
    int timer = 0;
    for (int i = 1; i <= n; ++i) iter[i] = head[i];
    par[1] = 0;
    dep[1] = 1;
    base[1] = val[1];
    dfn[1] = ++timer;
    sz[1] = 1;
    stk[++top] = 1;
    while (top > 0) {
        int u = stk[top];
        int e = iter[u];
        if (e != 0) {
            iter[u] = enxt[e];
            int v = eto[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            base[v] = base[u] + val[v];
            dfn[v] = ++timer;
            sz[v] = 1;
            stk[++top] = v;
        } else {
            --top;
            if (top > 0) sz[stk[top]] += sz[u];
        }
    }
}

// ---- Fenwick trees: range add, point query ----
static long long bit0[MAXN];  // constant term
static long long bit1[MAXN];  // coefficient of dep

static void bitAdd(long long *b, int i, long long v) {
    for (; i <= n; i += i & (-i)) b[i] += v;
}

static long long bitSum(long long *b, int i) {
    long long s = 0;
    for (; i > 0; i -= i & (-i)) s += b[i];
    return s;
}

// add v to every position of [l, r] (1-indexed); both ends are inside [1, n]
static void rangeAdd(long long *b, int l, int r, long long v) {
    if (l > r) return;
    bitAdd(b, l, v);
    if (r + 1 <= n) bitAdd(b, r + 1, -v);
}

// ---- fast input ----
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static long long readLong(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') {
        neg = 1;
        c = gc();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return neg ? -x : x;
}

// ---- fast output ----
static char obuf[1 << 22];
static int opos = 0;

static void flushOut(void) {
    if (opos > 0) {
        fwrite(obuf, 1, (size_t)opos, stdout);
        opos = 0;
    }
}

static void writeLong(long long x) {
    if (x == 0) {
        obuf[opos++] = '0';
        obuf[opos++] = '\n';
        return;
    }
    int neg = 0;
    unsigned long long u;
    if (x < 0) {
        neg = 1;
        u = (unsigned long long)(-(x + 1)) + 1ULL;  // safe for LLONG_MIN
    } else {
        u = (unsigned long long)x;
    }
    char tmp[24];
    int k = 0;
    while (u > 0) {
        tmp[k++] = (char)('0' + (int)(u % 10ULL));
        u /= 10ULL;
    }
    if (neg) obuf[opos++] = '-';
    while (k > 0) obuf[opos++] = tmp[--k];
    obuf[opos++] = '\n';
}

int main(void) {
    n = (int)readLong();
    m = (int)readLong();
    for (int i = 1; i <= n; ++i) val[i] = readLong();
    for (int i = 1; i < n; ++i) {
        int u = (int)readLong();
        int v = (int)readLong();
        addEdge(u, v);
        addEdge(v, u);
    }
    buildDfs();

    for (int i = 0; i < m; ++i) {
        long long op = readLong();
        long long x = readLong();
        if (op == 1) {
            long long a = readLong();
            rangeAdd(bit0, dfn[x], dfn[x] + sz[x] - 1, a);
        } else if (op == 2) {
            long long a = readLong();
            int l = dfn[x];
            int r = dfn[x] + sz[x] - 1;
            rangeAdd(bit1, l, r, a);
            rangeAdd(bit0, l, r, a * (long long)(1 - dep[x]));
        } else {
            long long ans = base[x] + bitSum(bit1, dfn[x]) * (long long)dep[x] + bitSum(bit0, dfn[x]);
            writeLong(ans);
            if (opos > (1 << 22) - 64) flushOut();
        }
    }
    flushOut();
    return 0;
}
