// LOJ #2130  "NOI2015" Package Manager
// ---------------------------------------------------------------------------
// Model
//   Every package i >= 1 depends on exactly one package par[i]; package 0 has
//   no dependency; there is no cycle.  Hence the dependency graph is a tree
//   rooted at 0 with parent par[i].
//
// Invariant: the set S of installed packages is ancestor-closed (if v in S
//   then par[v] in S).
//   Proof by induction over the operations.
//   - Initially S is empty and thus closed.
//   - install x: S' = S union path(0 -> x).  A node added by this operation is
//     either x or an ancestor of x, and its parent is the previous node on the
//     path, which is added as well; nodes already in S keep their ancestors.
//     So S' is closed.
//   - uninstall x: S' = S minus subtree(x).  Take v in S'.  Any ancestor a of v
//     either lies outside subtree(x) (then a in S since S closed) or is a
//     proper ancestor of x, which cannot be inside subtree(x); in both cases
//     a stays.  So S' is closed.
//   Consequently, for install x, the installed nodes of the root path form a
//   prefix of path(0 -> x).
//
// Answer of one operation
//   - install x: path(0 -> x) has dep[x]+1 nodes.  Since the installed part of
//     that path is a prefix, the number of newly installed packages is
//     (dep[x] + 1) - |path(0 -> x) intersect S|; the operation then marks the
//     whole path installed.
//   - uninstall x: exactly the installed nodes of subtree(x) change state, so
//     the answer is |subtree(x) intersect S|; the operation clears the subtree.
//
// Data structure: heavy-light decomposition + segment tree.
//   - HLD numbers the nodes by dfn so that
//       (a) every root path splits into O(log n) contiguous dfn intervals,
//       (b) subtree(x) is the single interval [dfn[x], dfn[x] + sz[x] - 1];
//   - the segment tree stores 1 for installed nodes, 0 otherwise, and supports
//     range assign (0/1) plus range sum, both O(log n).
//   - install: walk x upwards chain by chain, sum + assign 1 each interval.
//   - uninstall: sum + assign 0 on the subtree interval.
//
// Complexity
//   n nodes, q operations.  Build O(n); install O(log^2 n); uninstall
//   O(log n).  Total O(n + q log^2 n) time (well under 1 s for n,q = 1e5),
//   O(n) memory.
//
// Edge cases
//   - n = 1: the parent line is empty; path(0 -> 0) has one node.
//   - repeated install / uninstall of an already (un)installed package: the
//     formula yields 0 naturally, no special case.
//   - a chain of depth 1e5: every tree traversal here is iterative, so there is
//     no recursion-depth failure; segment-tree recursion is only O(log n) deep.
//   - int is enough: answers are at most n <= 1e5 and sums are at most 1e5.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;

static int n;
static int head_[MAXN], nxt_[MAXN], to_[MAXN], ecnt_;
static int par_[MAXN], dep_[MAXN], sz_[MAXN], heavy_[MAXN], top_[MAXN], dfn_[MAXN];
static int sum_[MAXN << 2], lazy_[MAXN << 2];   // lazy_: -1 = none, 0/1 = assign

// ------------------------------------------------------------------ fast IO
static char ibuf_[1 << 20];
static int ilen_ = 0, ipos_ = 0;
static inline int getChar() {
    if (ipos_ >= ilen_) {
        ilen_ = (int)fread(ibuf_, 1, sizeof(ibuf_), stdin);
        ipos_ = 0;
        if (ilen_ <= 0) return -1;
    }
    return (unsigned char)ibuf_[ipos_++];
}
static inline int readInt() {
    int c = getChar();
    while (c != -1 && (c < '0' || c > '9')) c = getChar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getChar(); }
    return x;
}
// 'install' and 'uninstall' differ by their first character ('i' / 'u').
static inline char readCmd() {
    int c = getChar();
    while (c != -1 && c != 'i' && c != 'u') c = getChar();
    return (char)c;
}

static char obuf_[1 << 16];
static int olen_ = 0;
static inline void flushOut() {
    if (olen_ > 0) { fwrite(obuf_, 1, olen_, stdout); olen_ = 0; }
}
static inline void writeInt(int x) {
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) {
        if (olen_ >= (int)sizeof(obuf_) - 1) flushOut();
        obuf_[olen_++] = tmp[--t];
    }
    if (olen_ >= (int)sizeof(obuf_) - 1) flushOut();
    obuf_[olen_++] = '\n';
}

// --------------------------------------------------------------- segment tree
static inline void segApply(int o, int l, int r, int val) {
    sum_[o] = val * (r - l + 1);
    lazy_[o] = val;
}
static inline void segPush(int o, int l, int r) {
    int v = lazy_[o];
    if (v == -1) return;
    int m = (l + r) >> 1;
    segApply(o << 1, l, m, v);
    segApply(o << 1 | 1, m + 1, r, v);
    lazy_[o] = -1;
}
static void segUpdate(int o, int l, int r, int ql, int qr, int val) {
    if (ql <= l && r <= qr) { segApply(o, l, r, val); return; }
    segPush(o, l, r);
    int m = (l + r) >> 1;
    if (ql <= m) segUpdate(o << 1, l, m, ql, qr, val);
    if (qr > m) segUpdate(o << 1 | 1, m + 1, r, ql, qr, val);
    sum_[o] = sum_[o << 1] + sum_[o << 1 | 1];
}
static int segQuery(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return sum_[o];
    segPush(o, l, r);
    int m = (l + r) >> 1, res = 0;
    if (ql <= m) res += segQuery(o << 1, l, m, ql, qr);
    if (qr > m) res += segQuery(o << 1 | 1, m + 1, r, ql, qr);
    return res;
}

// --------------------------------------------------------------------- HLD
static void addEdge(int u, int v) { to_[ecnt_] = v; nxt_[ecnt_] = head_[u]; head_[u] = ecnt_++; }

static int order_[MAXN], dfsStk_[MAXN], chainStk_[MAXN];

// Iterative heavy-light decomposition.
// Step 1: iterative DFS preorder (avoids recursion on a 1e5-deep chain).
// Step 2: reverse preorder accumulates subtree sizes and picks the heavy child.
// Step 3: heavy-first numbering; each subtree stays one contiguous interval
//         (all pending light subtrees of a node are pushed on a stack above
//         everything pushed earlier, so they are all numbered before leaving
//         that subtree), and each root path is O(log n) intervals.
static void buildHLD() {
    int cnt = 0, sp = 0;
    dfsStk_[sp++] = 0;
    while (sp > 0) {
        int v = dfsStk_[--sp];
        order_[cnt++] = v;
        for (int e = head_[v]; e != -1; e = nxt_[e]) {
            int u = to_[e];
            dep_[u] = dep_[v] + 1;
            dfsStk_[sp++] = u;
        }
    }
    for (int i = 0; i < n; i++) { sz_[i] = 1; heavy_[i] = -1; }
    for (int i = cnt - 1; i >= 0; i--) {
        int v = order_[i];
        int p = par_[v];
        if (p >= 0) {
            sz_[p] += sz_[v];
            if (heavy_[p] == -1 || sz_[v] > sz_[heavy_[p]]) heavy_[p] = v;
        }
    }
    int timer = 0, csp = 0;
    chainStk_[csp++] = 0;
    while (csp > 0) {
        int h = chainStk_[--csp];
        for (int v = h; v != -1; v = heavy_[v]) {
            top_[v] = h;
            dfn_[v] = timer++;
            for (int e = head_[v]; e != -1; e = nxt_[e]) {
                int u = to_[e];
                if (u != heavy_[v]) chainStk_[csp++] = u;
            }
        }
    }
}

int main() {
    n = readInt();
    memset(head_, -1, sizeof(head_));
    ecnt_ = 0;
    par_[0] = -1;
    dep_[0] = 0;
    for (int i = 1; i < n; i++) {
        int p = readInt();
        par_[i] = p;
        addEdge(p, i);
    }
    buildHLD();
    memset(lazy_, -1, sizeof(lazy_));

    int q = readInt();
    for (int qi = 0; qi < q; qi++) {
        char c = readCmd();
        int x = readInt();
        int ans;
        if (c == 'i') {
            int orig = x, got = 0;
            while (top_[x] != 0) {
                got += segQuery(1, 0, n - 1, dfn_[top_[x]], dfn_[x]);
                segUpdate(1, 0, n - 1, dfn_[top_[x]], dfn_[x], 1);
                x = par_[top_[x]];
            }
            got += segQuery(1, 0, n - 1, 0, dfn_[x]);
            segUpdate(1, 0, n - 1, 0, dfn_[x], 1);
            ans = dep_[orig] + 1 - got;
        } else {
            int l = dfn_[x], r = dfn_[x] + sz_[x] - 1;
            ans = segQuery(1, 0, n - 1, l, r);
            segUpdate(1, 0, n - 1, l, r, 0);
        }
        writeInt(ans);
    }
    flushOut();
    return 0;
}
