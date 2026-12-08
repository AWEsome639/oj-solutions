// LOJ #10141 - Tree Coloring (SDOI 2011)
// Task: tree with n nodes, m operations.
//   C a b c : assign every node on the simple path a-b the color c
//   Q a b   : report the number of maximal same-color runs on the path a-b
// Constraints: n,m <= 1e5, colors in [0,1e9], 1000 ms, 512 MiB.
//
// Algorithm: Heavy-Light Decomposition + lazy segment tree.
//
// Segment tree node stores (lc, rc, cnt):
//   lc  = color of the leftmost position of this interval in DFS order
//   rc  = color of the rightmost position
//   cnt = number of maximal same-color runs inside the interval
// Merge of adjacent intervals L (left) and R (right):
//   cnt = L.cnt + R.cnt - (L.rc == R.lc ? 1 : 0)
// because exactly one run disappears at the junction when the boundary colors
// are equal; otherwise no run merges. This merge is associative, so the tree
// works. A whole-interval assignment makes the interval one run:
//   (lc, rc, cnt) = (c, c, 1), stored as a lazy tag.
//
// Path query, proof of the key identity:
//   Let w = LCA(u,v), A = node sequence u..w, B = w..v, P = u..w..v.
//   For any sequence S let g(S) be 1 + (number of adjacent pairs in S with
//   different colors). Then g(S) is exactly the number of color runs.
//   A and B share the single node w and nothing else; concatenating A and B
//   at w introduces no new adjacent pair, therefore
//       g(P) = 1 + trans(A) + trans(B) = g(A) + g(B) - 1.
//   So answer(u,v) = countUp(u,w) + countUp(v,w) - 1, where countUp(x,w)
//   counts the runs on x..w (both endpoints included). Direction does not
//   matter, because a sequence and its reverse have the same run count.
//   For u == v: 1 + 1 - 1 = 1, correct.
//
// countUp(x,anc) climbs chains from x to anc (anc is an ancestor of x).
// For each chain piece [top..x] the segment tree returns (lc at top,
// rc at x, cnt). The piece processed next is higher, its bottom node is
// par[top] and its rc is the color of par[top]; therefore the junction
// between consecutive pieces merges one run iff prevTopColor == s.rc.
// Sum of cnt minus the number of such junctions is the answer.
//
// Complexity: O((n + m) * log^2 n) time, O(n) memory.
// Every path is O(log n) chain pieces (one per light edge), each segment
// tree query/assignment is O(log n). With n,m <= 1e5 this is about
// 1e5 * 17 * 17 = 2.9e7 elementary steps, within the 1000 ms limit.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static const int MAXE = 2 * MAXN;

int n, m;
int initColor[MAXN];

int head[MAXN], nxt[MAXE], to[MAXE], ecnt;

static inline void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

// ---------- HLD ----------
int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int chainTop[MAXN], posOf[MAXN], nodeAt[MAXN], curPos;

void buildHLD() {
    static int order[MAXN];
    static int stk[MAXN];
    int oc = 0, sp = 0;
    par[1] = 0;
    dep[1] = 0;
    stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        order[oc++] = u;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            stk[sp++] = v;
        }
    }
    for (int i = oc - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        heavy[u] = 0;
        int best = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (par[v] != u) continue;
            sz[u] += sz[v];
            if (sz[v] > best) {
                best = sz[v];
                heavy[u] = v;
            }
        }
    }
    curPos = 0;
    int sp2 = 0;
    stk[sp2++] = 1;
    chainTop[1] = 1;
    while (sp2) {
        int ctop = stk[--sp2];
        int x = ctop;
        while (x) {
            chainTop[x] = ctop;
            posOf[x] = curPos;
            nodeAt[curPos] = x;
            ++curPos;
            for (int e = head[x]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (par[v] == x && v != heavy[x]) stk[sp2++] = v;
            }
            x = heavy[x];
        }
    }
}

// ---------- Lazy segment tree ----------
// tag == -1 means "no pending assignment" (colors are non-negative).
struct Node {
    int lc, rc, cnt, tag;
} seg[MAXN << 2];

static inline void pull(int o) {
    int L = o << 1, R = o << 1 | 1;
    seg[o].lc = seg[L].lc;
    seg[o].rc = seg[R].rc;
    seg[o].cnt = seg[L].cnt + seg[R].cnt - (seg[L].rc == seg[R].lc ? 1 : 0);
}

static inline void applyTag(int o, int c) {
    seg[o].lc = c;
    seg[o].rc = c;
    seg[o].cnt = 1;
    seg[o].tag = c;
}

static inline void push(int o) {
    int t = seg[o].tag;
    if (t != -1) {
        applyTag(o << 1, t);
        applyTag(o << 1 | 1, t);
        seg[o].tag = -1;
    }
}

void build(int o, int l, int r) {
    seg[o].tag = -1;
    if (l == r) {
        int c = initColor[nodeAt[l]];
        seg[o].lc = c;
        seg[o].rc = c;
        seg[o].cnt = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(o << 1, l, mid);
    build(o << 1 | 1, mid + 1, r);
    pull(o);
}

void assignRange(int o, int l, int r, int ql, int qr, int c) {
    if (ql <= l && r <= qr) {
        applyTag(o, c);
        return;
    }
    push(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) assignRange(o << 1, l, mid, ql, qr, c);
    if (qr > mid) assignRange(o << 1 | 1, mid + 1, r, ql, qr, c);
    pull(o);
}

struct Res {
    int lc, rc, cnt;
};

Res queryRange(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        Res res;
        res.lc = seg[o].lc;
        res.rc = seg[o].rc;
        res.cnt = seg[o].cnt;
        return res;
    }
    push(o);
    int mid = (l + r) >> 1;
    if (qr <= mid) return queryRange(o << 1, l, mid, ql, qr);
    if (ql > mid) return queryRange(o << 1 | 1, mid + 1, r, ql, qr);
    Res a = queryRange(o << 1, l, mid, ql, qr);
    Res b = queryRange(o << 1 | 1, mid + 1, r, ql, qr);
    Res res;
    res.lc = a.lc;
    res.rc = b.rc;
    res.cnt = a.cnt + b.cnt - (a.rc == b.lc ? 1 : 0);
    return res;
}

// ---------- Path operations ----------
int lcaOf(int u, int v) {
    while (chainTop[u] != chainTop[v]) {
        if (dep[chainTop[u]] > dep[chainTop[v]])
            u = par[chainTop[u]];
        else
            v = par[chainTop[v]];
    }
    return dep[u] < dep[v] ? u : v;
}

void pathAssign(int u, int v, int c) {
    while (chainTop[u] != chainTop[v]) {
        if (dep[chainTop[u]] > dep[chainTop[v]]) {
            assignRange(1, 0, n - 1, posOf[chainTop[u]], posOf[u], c);
            u = par[chainTop[u]];
        } else {
            assignRange(1, 0, n - 1, posOf[chainTop[v]], posOf[v], c);
            v = par[chainTop[v]];
        }
    }
    int l = posOf[u], r = posOf[v];
    if (l > r) {
        int t = l;
        l = r;
        r = t;
    }
    assignRange(1, 0, n - 1, l, r, c);
}

// Number of color runs on the path x..anc. anc must be an ancestor of x.
int countUp(int x, int anc) {
    int total = 0;
    int prevTopColor = -1;  // color at the top of the previous (deeper) piece
    while (dep[chainTop[x]] > dep[anc]) {
        Res s = queryRange(1, 0, n - 1, posOf[chainTop[x]], posOf[x]);
        total += s.cnt;
        if (prevTopColor == s.rc) --total;
        prevTopColor = s.lc;
        x = par[chainTop[x]];
    }
    Res s = queryRange(1, 0, n - 1, posOf[anc], posOf[x]);
    total += s.cnt;
    if (prevTopColor == s.rc) --total;
    return total;
}

int pathCount(int u, int v) {
    int w = lcaOf(u, v);
    return countUp(u, w) + countUp(v, w) - 1;
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &initColor[i]);
    memset(head, -1, sizeof(head));
    ecnt = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        addEdge(u, v);
        addEdge(v, u);
    }
    buildHLD();
    build(1, 0, n - 1);
    char op[8];
    for (int i = 0; i < m; ++i) {
        scanf("%s", op);
        if (op[0] == 'C') {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            pathAssign(a, b, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            printf("%d\n", pathCount(a, b));
        }
    }
    return 0;
}
