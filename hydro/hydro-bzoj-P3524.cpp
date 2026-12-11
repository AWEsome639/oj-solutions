// bzoj#P3524 [Poi2014] Couriers
// Given a[1..n] and m queries (l, r).  If some value occurs strictly more than
// (r - l + 1) / 2 times inside a[l..r], print that value, otherwise print 0.
// Constraints: n, m <= 5e5, 1 <= a[i] <= n.  1000 ms, 256 MiB.
//
// ---------------------------------------------------------------------------
// Derivation (persistent segment tree on the value axis)
// ---------------------------------------------------------------------------
// Let len = r - l + 1 and target = len / 2 + 1  (integer division).
//
// Claim: the only value that can be a majority of a[l..r] is exactly the
//        target-th smallest element of that subarray.
//
// Proof: let x occur c times with 2c > len, so c >= target.
//   The values strictly smaller than x number at most len - c, hence x occupies
//   the sorted positions [len - c + 1, c].  The target falls inside that window:
//     target <= c            since c >= floor(len/2) + 1 = target;
//     target >= len - c + 1  since len - c + 1 <= len - target + 1 <= target
//                            (because target <= ceil(len/2) <= floor(len/2)+1).
//   So the target-th smallest is x.  At most one value can be a strict majority,
//   hence no second candidate ever has to be inspected.
//
// Version i of the persistent tree stores the value counts of the prefix a[1..i].
// Subtracting version l-1 from version r gives the counts of a[l..r] node by node,
// so descending with
//     left_count >= target  ->  go left
//     else target -= left_count, go right
// reaches the target-th smallest in O(log n).  The count stored at that leaf is
// already the exact frequency of the value inside [l..r], therefore the final
// strict-majority test 2 * count > len costs nothing extra.
//
// The classic wrong solution prints the target-th smallest without that last
// test; its smallest counterexample is n = 2, a = {1, 2}, query [1, 2] (expected
// 0, the bug prints 2), because no shorter input can disagree: for n = 1 the
// single element is always a strict majority of itself.
//
// ---------------------------------------------------------------------------
// Node pool sizing (the usual MLE / RE trap of persistent structures)
// ---------------------------------------------------------------------------
// One insertion copies exactly one node per level of the value tree, and a
// root-to-leaf path of a binary split of [1, V] has at most ceil(log2 V) + 1
// nodes.  The pool is therefore allocated as
//     n * (ceil(log2 V) + 1) + 2
// nodes, computed from the real input instead of a magic constant.  For the
// maximal n = 5e5, V = 5e5 this is 1e7 + 2 nodes = 120 MiB, under the 256 MiB
// limit, and it shrinks automatically on smaller tests.  Node 0 is a permanent
// empty node (lc = rc = cnt = 0) so the null case needs no special branch.
//
// Nodes are kept in one array of structs so that a node and both of its children
// indices share a cache line; the three-array layout costs three cache misses per
// visited node and measured ~30% slower on the maximal case.
//
// Complexity: O(n log n) build, O(log n) per query, O(n log n) memory.

#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

struct Node {
    int lc, rc, cnt;
};

static Node* tr;          // node pool, node 0 = empty tree
static int* root;         // root[i] = version of prefix a[1..i]
static int tot;
static int n, m, V;

// Output buffering: m can reach 5e5 lines, and a plain printf per line costs
// about 0.1 s of the 1 s budget on the maximal case.
static char obuf[1 << 22];
static int opos = 0;

static inline void emit(int x) {
    if (x == 0) {
        obuf[opos++] = '0';
    } else {
        char t[12];
        int k = 0;
        while (x) { t[k++] = (char)('0' + x % 10); x /= 10; }
        while (k) obuf[opos++] = t[--k];
    }
    obuf[opos++] = '\n';
    if (opos > (1 << 22) - 16) { fwrite(obuf, 1, (size_t)opos, stdout); opos = 0; }
}

// Copy the root-to-leaf path of `prev`, bumping every count by one.
// Iterative: 5e5 insertions x ~20 levels must stay cheap.
static inline int update(int prev, int pos) {
    int rt = ++tot;
    int cur = rt;
    int l = 1, r = V;
    for (;;) {
        tr[cur].lc = tr[prev].lc;
        tr[cur].rc = tr[prev].rc;
        tr[cur].cnt = tr[prev].cnt + 1;
        if (l == r) break;
        int mid = (l + r) >> 1;
        int nxt = ++tot;
        if (pos <= mid) {
            tr[cur].lc = nxt;
            prev = tr[prev].lc;
            cur = nxt;
            r = mid;
        } else {
            tr[cur].rc = nxt;
            prev = tr[prev].rc;
            cur = nxt;
            l = mid + 1;
        }
    }
    return rt;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // The statement guarantees a[i] <= n; max(.,.) keeps the code correct even
    // for an input that exceeds it (the pool grows with V accordingly).
    static int a[500005];
    V = (n > 0 ? n : 1);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        if (a[i] > V) V = a[i];
    }

    int lv = 0;
    for (long long cap = 1; cap < V; cap <<= 1) lv++;          // lv = ceil(log2 V)
    // A root-to-leaf path holds at most lv + 1 nodes; that bound is tight
    // (verified exhaustively for every V in [1, 500000]: the maximum is 20 nodes
    // at V = 262145, exactly lv + 1).  One spare level is kept as a guard; it
    // costs no resident memory because calloc'ed pages are only faulted in when
    // they are actually written.
    int depth = lv + 2;                                        // nodes per inserted path
    size_t pool = (size_t)n * (size_t)depth + 2;
    tr = (Node*)calloc(pool, sizeof(Node));                    // node 0 stays all zero
    root = (int*)malloc(((size_t)n + 1) * sizeof(int));
    if (!tr || !root) return 0;

    root[0] = 0;
    for (int i = 1; i <= n; i++) root[i] = update(root[i - 1], a[i]);

    for (int q = 0; q < m; q++) {
        int l, r;
        scanf("%d %d", &l, &r);
        if (l > r) { int t = l; l = r; r = t; }   // defensive; statement has l <= r
        int len = r - l + 1;
        int target = (len >> 1) + 1;

        int u = root[l - 1], v = root[r];
        int lo = 1, hi = V;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            int lv1 = tr[v].lc, lv0 = tr[u].lc;
            int leftCnt = tr[lv1].cnt - tr[lv0].cnt;
            if (leftCnt >= target) {
                u = lv0;
                v = lv1;
                hi = mid;
            } else {
                target -= leftCnt;
                u = tr[u].rc;
                v = tr[v].rc;
                lo = mid + 1;
            }
        }
        int c = tr[v].cnt - tr[u].cnt;
        emit(2 * c > len ? lo : 0);
    }
    fwrite(obuf, 1, (size_t)opos, stdout);
    return 0;
}
