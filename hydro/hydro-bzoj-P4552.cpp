// BZOJ 4552 / Hydro bzoj-P4552  [TJOI2016 & HEOI2016] Sort
//
// Statement: a[1..n] is a permutation of 1..n. There are m operations
//   "0 l r" -> sort a[l..r] ascending,  "1 l r" -> sort a[l..r] descending.
// After all operations, print a[q].   1 <= n,m <= 1e5, 1 <= q,l,r <= n.
//
// DERIVATION (dichotomy on the answer):
//   Simulating real sorts is O(m n log n). Instead, fix a threshold x and map the
//   permutation to a 0/1 array  b[i] = (a[i] >= x).
//   Inside any segment we sort, the elements >= x are exactly the LARGEST ones
//   (the value comparison a[i] >= x only depends on the ordering of values), so:
//     - ascending  sort of [l,r] pushes every 1 to the right end of [l,r];
//     - descending sort of [l,r] pushes every 1 to the left  end of [l,r].
//   Therefore all m operations act on b with only two primitives: read the count
//   of 1s in [l,r] (range sum), then overwrite a prefix/suffix of [l,r] by
//   0 or 1 (range assign). A lazy segment tree does both in O(log n).
//   Let f(x) = value of b'[q] after the simulation.
//     * f is non-increasing in x (raising the threshold can only turn 1s into 0s,
//       and the whole simulation is monotone in that transform), and
//     * f(a[q]) = 1, f(a[q]+1) = 0, because b[q] = 1 exactly when a[q] >= x.
//   So the answer is the LARGEST x in [1,n] with f(x) = 1: binary search it.
//
// Complexity: O(n log n) per feasibility test (build + m range ops + point query),
//   O(log n) tests  =>  O((n + m) log^2 n) time, O(n) memory.
//   For n = m = 1e5 that is about 3e7 elementary segment-tree steps.
#include <cstdio>
#include <vector>
using namespace std;

static int n, m, q;
static vector<int> a;                 // permutation, 1-indexed
static vector<int> op, ql, qr;        // the m operations, 0-indexed

static vector<int> sumv;              // segment tree: number of 1s in the node
static vector<int> tag;               // -1 = no pending assign, 0/1 = assign value
static vector<int> b;                 // 0/1 array of the current threshold test

// Build the tree on b[l..r].
static void build(int node, int l, int r) {
    tag[node] = -1;
    if (l == r) { sumv[node] = b[l]; return; }
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
    sumv[node] = sumv[node << 1] + sumv[node << 1 | 1];
}

// Whole node [l,r] becomes v (v is 0 or 1).
static void apply(int node, int l, int r, int v) {
    sumv[node] = v ? (r - l + 1) : 0;
    tag[node] = v;
}

static void push(int node, int l, int r) {
    int t = tag[node];
    tag[node] = -1;
    if (t < 0 || l == r) return;
    int mid = (l + r) >> 1;
    apply(node << 1, l, mid, t);
    apply(node << 1 | 1, mid + 1, r, t);
}

// Assign v to every position in [L,R].
static void assignRange(int node, int l, int r, int L, int R, int v) {
    if (L <= l && r <= R) { apply(node, l, r, v); return; }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (L <= mid) assignRange(node << 1, l, mid, L, R, v);
    if (R > mid) assignRange(node << 1 | 1, mid + 1, r, L, R, v);
    sumv[node] = sumv[node << 1] + sumv[node << 1 | 1];
}

// Number of 1s in [L,R].
static int querySum(int node, int l, int r, int L, int R) {
    if (L <= l && r <= R) return sumv[node];
    push(node, l, r);
    int mid = (l + r) >> 1, res = 0;
    if (L <= mid) res += querySum(node << 1, l, mid, L, R);
    if (R > mid) res += querySum(node << 1 | 1, mid + 1, r, L, R);
    return res;
}

static int pointQuery(int node, int l, int r, int p) {
    if (l == r) return sumv[node];
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (p <= mid) return pointQuery(node << 1, l, mid, p);
    return pointQuery(node << 1 | 1, mid + 1, r, p);
}

// True iff, with threshold x, position q holds 1 after all m sorts.
static bool feasible(int x) {
    for (int i = 1; i <= n; ++i) b[i] = (a[i] >= x) ? 1 : 0;
    build(1, 1, n);
    for (int k = 0; k < m; ++k) {
        int l = ql[k], r = qr[k];
        int cnt = querySum(1, 1, n, l, r);   // how many values >= x lie in [l,r]
        if (cnt == 0) continue;              // nothing to move
        if (op[k] == 0) {                    // ascending: 1s go to the right end
            assignRange(1, 1, n, r - cnt + 1, r, 1);
            if (r - cnt >= l) assignRange(1, 1, n, l, r - cnt, 0);
        } else {                             // descending: 1s go to the left end
            assignRange(1, 1, n, l, l + cnt - 1, 1);
            if (l + cnt <= r) assignRange(1, 1, n, l + cnt, r, 0);
        }
    }
    return pointQuery(1, 1, n, q) == 1;
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    op.assign(m, 0); ql.assign(m, 0); qr.assign(m, 0);
    for (int k = 0; k < m; ++k) {
        int o, l, r;
        scanf("%d%d%d", &o, &l, &r);
        if (l > r) { int t = l; l = r; r = t; }   // defensive, statement has l<=r
        op[k] = o; ql[k] = l; qr[k] = r;
    }
    scanf("%d", &q);
    b.assign(n + 1, 0);
    sumv.assign(4 * (n + 2), 0);
    tag.assign(4 * (n + 2), -1);

    int lo = 1, hi = n, ans = 1;
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (feasible(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
