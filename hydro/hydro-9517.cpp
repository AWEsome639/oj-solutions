// Hydro 9517 (luogu P5494) - [template] segment tree splitting
//
// Model
// -----
// Each multiset is a dynamic segment tree over the value domain [1, V].
// A node stores how many occurrences fall inside its value interval; only
// intervals with a positive count are allocated, so a set with k distinct
// values costs O(k log V) nodes.
//
// Operations
// ----------
// 0 p x y : split values in [x, y] out of set p into a new set.
//           Subtrees completely inside [x, y] are detached in O(1) (one
//           pointer move); a fresh node is needed only on the O(log V)
//           boundary nodes that are shared by the two results.  So the cost
//           is O(log V), not O(number of moved occurrences).
// 1 p t   : merge set t into set p.  Recursive tree union: counts are added
//           and the absorbed node is pushed onto a free list, so merges never
//           increase the node pool.
// 2 p x q : insert x copies of value q - ordinary point add, O(log V).
// 3 p x y : count occurrences in [x, y] - ordinary range sum, O(log V).
// 4 p k   : k-th smallest, or -1 - descend by left-subtree counts, O(log V).
//
// Counts reach n * m = 4e10, so every sum is 64-bit.
// Total O((n + m) log V) time, O(number of live nodes) memory.
// The segment-tree recursion depth is O(log V) <= 18, so no deep recursion.
//
// Pure ASCII, C++14, standard IO only.

#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXV = 200005;      // value domain and number of sets
static const int MAXNODE = 7000000;  // node pool, 16 bytes each

static int lc[MAXNODE], rc[MAXNODE];
static long long sm[MAXNODE];
static int tot;        // last allocated node id (0 is the null node)
static int freeHead;   // free list, threaded through lc[]

static inline int newNode() {
    if (freeHead) {
        int u = freeHead;
        freeHead = lc[u];
        lc[u] = rc[u] = 0;
        sm[u] = 0;
        return u;
    }
    return ++tot;
}

static inline void freeNode(int u) {
    lc[u] = freeHead;   // next pointer of the free list
    freeHead = u;
}

static long long a[MAXV];
static int root[MAXV];

// Build the initial tree of multiset 1; nodes are created only for intervals
// that contain at least one occurrence.
static int build(int l, int r) {
    if (l == r) {
        if (a[l] == 0) return 0;
        int u = newNode();
        sm[u] = a[l];
        return u;
    }
    int mid = (l + r) >> 1;
    int L = build(l, mid);
    int R = build(mid + 1, r);
    if (!L && !R) return 0;
    int u = newNode();
    lc[u] = L;
    rc[u] = R;
    sm[u] = sm[L] + sm[R];
    return u;
}

static void add(int &u, int l, int r, int pos, long long v) {
    if (!u) u = newNode();
    if (l == r) { sm[u] += v; return; }
    int mid = (l + r) >> 1;
    if (pos <= mid) add(lc[u], l, mid, pos, v);
    else add(rc[u], mid + 1, r, pos, v);
    sm[u] = sm[lc[u]] + sm[rc[u]];
}

static long long query(int u, int l, int r, int ql, int qr) {
    if (!u || qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return sm[u];
    int mid = (l + r) >> 1;
    return query(lc[u], l, mid, ql, qr) + query(rc[u], mid + 1, r, ql, qr);
}

// k-th smallest (1-based); caller guarantees sm[u] >= k.
static long long kth(int u, int l, int r, long long k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (sm[lc[u]] >= k) return kth(lc[u], l, mid, k);
    return kth(rc[u], mid + 1, r, k - sm[lc[u]]);
}

// Move every value in [ql, qr] from tree x to tree y.
// A subtree fully inside [ql, qr] is detached with "y = x; x = 0".
// Only partially covered nodes are duplicated (one new node each).
static void split(int &x, int &y, int l, int r, int ql, int qr) {
    if (!x) return;
    if (ql <= l && r <= qr) { y = x; x = 0; return; }
    int mid = (l + r) >> 1;
    if (!y) y = newNode();
    if (ql <= mid) split(lc[x], lc[y], l, mid, ql, qr);
    if (qr > mid) split(rc[x], rc[y], mid + 1, r, ql, qr);
    sm[x] = sm[lc[x]] + sm[rc[x]];
    if (sm[x] == 0) { freeNode(x); x = 0; }
    sm[y] = sm[lc[y]] + sm[rc[y]];
    if (sm[y] == 0) { freeNode(y); y = 0; }
}

// Union of two value trees; b is consumed and its nodes are recycled.
static int merge(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    lc[a] = merge(lc[a], lc[b]);
    rc[a] = merge(rc[a], rc[b]);
    sm[a] += sm[b];
    freeNode(b);
    return a;
}

int main() {
    int n, m;
    if (scanf("%d%d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; ++i) {
        long long v;
        scanf("%lld", &v);
        a[i] = v;
    }
    int V = max(n, m);       // every value / query bound is at most max(n, m)
    int cnt = 1;             // number of multisets created so far
    root[1] = build(1, V);
    for (int i = 0; i < m; ++i) {
        int op;
        if (scanf("%d", &op) != 1) break;
        if (op == 0) {
            int p, x, y;
            scanf("%d%d%d", &p, &x, &y);
            if (x < 1) x = 1;
            if (y > V) y = V;
            ++cnt;
            if (x <= y) split(root[p], root[cnt], 1, V, x, y);
        } else if (op == 1) {
            int p, t;
            scanf("%d%d", &p, &t);
            if (p != t) {
                root[p] = merge(root[p], root[t]);
                root[t] = 0;
            }
        } else if (op == 2) {
            int p, x, q;
            scanf("%d%d%d", &p, &x, &q);
            add(root[p], 1, V, q, x);
        } else if (op == 3) {
            int p, x, y;
            scanf("%d%d%d", &p, &x, &y);
            if (y > V) y = V;
            if (x > y) printf("0\n");
            else printf("%lld\n", query(root[p], 1, V, x, y));
        } else {
            int p;
            long long k;
            scanf("%d%lld", &p, &k);
            if (sm[root[p]] < k) printf("-1\n");
            else printf("%lld\n", kth(root[p], 1, V, k));
        }
    }
    return 0;
}
