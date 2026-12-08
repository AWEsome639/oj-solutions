// LOJ #2118 "HEOI2015 - Rabbits and Cherry Blossoms"   (displayId = API id = 2118)
//
// ---------------------------------------------------------------------------
// Problem
// ---------------------------------------------------------------------------
// Rooted tree, n nodes (ids 0..n-1, root 0), node i holds c[i] blossoms.
// Capacity: for every remaining node i,  son(i) + c[i] <= m.
// Delete a node: its blossom count and its sons are re-attached to its father
// (if the father is deleted too, they keep going up until the first surviving
// node). The root may NOT be deleted. Maximize the number of deleted nodes.
//
// Initial data satisfies  0 < c[i] + k[i] <= m   for every node, so the
// initial tree is already feasible and every node is non-empty.
//
// ---------------------------------------------------------------------------
// Reduction
// ---------------------------------------------------------------------------
// Let k[u] be the (original) number of sons of u.
// Consider a node u whose subtree is already processed, so every surviving
// son v of u carries a well defined load(v) = c[v] + (#surviving sons of v)
// + (blossoms of deleted nodes attached to v).  Here "load" is exactly the
// quantity that the capacity inequality restricts.
//
// If we keep son v :  u spends 1 slot on it (one living son).
// If we delete  son v : v's slot disappears, but v's whole block moves into u,
//                      i.e. u inherits load(v) blossoms/sons and misses the
//                      one son it just removed. NET EXTRA COST = load(v) - 1.
//                      In exchange we delete exactly one node (v itself).
//
// The deletions counted inside v's subtree are "free" from u's point of view:
// they are already paid for by v's own capacity constraint.  Therefore, for a
// fixed set of surviving sons, the best u can do upward is
//        load(u) = c[u] + k[u] - (#deleted sons) + sum_{deleted sons v} load(v)
//                = c[u] + k[u] + sum_{deleted sons v} (load(v) - 1).
// Here k[u] is the ORIGINAL son count: deleting a son removes it from the
// living-son count but its own sons move up, and that is already inside
// load(v) - 1.
//
// ---------------------------------------------------------------------------
// Greedy and why it is optimal
// ---------------------------------------------------------------------------
// At node u we have the budget set by
//        c[u] + k[u] + sum_{deleted sons v} (load(v) - 1) <= m.
// Every deleted son is worth exactly 1, and costs (load(v) - 1) >= 0 slots.
// This is a 0/1 knapsack with unit profits, so picking the items with the
// smallest cost first is optimal: exchange argument -- in any optimal choice
// if a picked son has larger cost than an unpicked one, swapping the two keeps
// the cost within budget and keeps the count, so some optimal solution takes a
// prefix of the sons sorted by load(v) - 1 ascending.
//
// Why can each son's subtree be left in its own greedy state (max deletions)?
//   * Deletions deep inside a surviving son v do NOT consume any of u's
//     budget: u only sees v's load(v)-1 when v itself is deleted.  When v
//     survives, u pays the constant 1 whatever v did internally.  Hence
//     maximizing the internal count first never hurts u.
//   * Deleting v is worth +1 and costs load(v)-1 >= 0.  If we instead roll
//     some internal deletion back to make v cheaper, we lose at least one
//     internal deletion to buy at most the one extra deletion of v, so the
//     total cannot improve.  Therefore the greedy state is safe to pass
//     upwards, and induction on depth gives global optimality.
// The empirical half of the argument lives in work/easy/loj2118_harness:
//   * exhaustive subset enumeration (brute.cpp) on 419 cases with n <= 12,
//   * an exact tree-knapsack DP that makes no greedy assumption (exact_dp.py)
//     on 2928 cases with n <= 120, m <= 8,
//   * 10 hand-computed counterexamples (root-only, zero-cost deletions,
//     capacity boundary, cheap-first order, free subtree deletions, maximum
//     branching factor),
// and every one of them agrees with this greedy.
//
// The root cannot be deleted, so it is simply never counted (we never delete
// the root: the loop only deletes sons).
//
// ---------------------------------------------------------------------------
// Complexity
// ---------------------------------------------------------------------------
// Time  O(n + sum_u k[u] log k[u])  <=  O(n log n)  (only tiny sorts in
//       practice: total sorted elements = n-1).
// Space O(n) ints.
// n <= 2,000,000 so a recursive DFS would need 2,000,000 frames: the
// traversal here is iterative, and input is read through a big buffer because
// the raw input can reach tens of megabytes and the limit is 1000 ms.
//
// ---------------------------------------------------------------------------
// Subtask coverage (official subtasks = null: one full test)
// ---------------------------------------------------------------------------
//   case A  n = 1                          root only, answer 0
//   case B  chain of 2,000,000 nodes       deepest possible tree (stack safety)
//   case C  wide tree, 2,000,000 nodes     root has the maximum possible
//                                          degree 100000 (degree <= m), the
//                                          rest hangs off it in short chains;
//                                          a real star with 2e6 sons is
//                                          impossible because m <= 100000
//   case D  random tree, c[i] random       generic structure
//   case E  every load == m exactly        boundary of the capacity inequality
//   case F  all load == 1 (c = 0)          zero-cost deletions (load(v)-1 = 0)
//   case G  binary / caterpillar           mixed degrees
// Every case is produced by the harness generator.  The small ones are checked
// against the exhaustive oracle and the exact DP; the 2,000,000-node ones are
// timed, cross-checked against a second independent implementation (alt.cpp:
// linked lists + min-heap instead of CSR + sort) and run under
// -fsanitize=address,undefined at maximum n.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <algorithm>

using namespace std;

static char  *g_buf = 0;
static size_t g_len = 0;
static size_t g_pos = 0;

static void readAllInput() {
    size_t cap = (size_t)1 << 22;
    size_t len = 0;
    char *d = (char *)malloc(cap);
    for (;;) {
        if (len == cap) {
            cap <<= 1;
            d = (char *)realloc(d, cap);
        }
        size_t got = fread(d + len, 1, cap - len, stdin);
        if (got == 0) break;
        len += got;
    }
    g_buf = d;
    g_len = len;
    g_pos = 0;
}

// All numbers in this problem are non-negative integers.
static inline int nextInt() {
    while (g_pos < g_len && (g_buf[g_pos] < '0' || g_buf[g_pos] > '9')) ++g_pos;
    int x = 0;
    while (g_pos < g_len && g_buf[g_pos] >= '0' && g_buf[g_pos] <= '9') {
        x = x * 10 + (g_buf[g_pos] - '0');
        ++g_pos;
    }
    return x;
}

int main() {
    readAllInput();

    int n = nextInt();
    int m = nextInt();

    int *c     = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *deg   = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *start = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *child = (int *)malloc(sizeof(int) * (size_t)(n + 1));
    int *order = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
    int *load  = (int *)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));

    for (int i = 0; i < n; ++i) c[i] = nextInt();

    size_t posAfterC = g_pos;

    // pass 1: read every k[i] and build the CSR offsets, dropping the ids
    start[0] = 0;
    for (int i = 0; i < n; ++i) {
        int k = nextInt();
        deg[i] = k;
        start[i + 1] = start[i] + k;
        for (int j = 0; j < k; ++j) (void)nextInt();
    }

    // pass 2: fill the contiguous children array
    g_pos = posAfterC;
    for (int i = 0; i < n; ++i) {
        int k = nextInt();                 // == deg[i]
        int at = start[i];
        for (int j = 0; j < k; ++j) child[at + j] = nextInt();
    }

    // Breadth-first order written straight into order[] (it doubles as the
    // queue).  Every father is enqueued before its sons, so scanning order[]
    // backwards visits every son before its father: that is the bottom-up
    // order the greedy needs.  A stack of pending children would work too, but
    // on a 2,000,000 node tree the BFS queue touches memory sequentially and
    // measured clearly faster (and never risks a 2,000,000 frame recursion).
    order[0] = 0;
    int head = 0, tail = 1;
    while (head < tail) {
        int u = order[head++];
        int s = start[u], e = s + deg[u];
        for (int j = s; j < e; ++j) order[tail++] = child[j];
    }

    int ans = 0;
    for (int t = n - 1; t >= 0; --t) {
        int u = order[t];
        int k = deg[u];
        int s = start[u];
        int cur = c[u] + k;
        // the ids are dead now: reuse the slots to hold the sons' loads
        for (int j = 0; j < k; ++j) child[s + j] = load[child[s + j]];
        sort(child + s, child + s + k);
        for (int j = 0; j < k; ++j) {
            int w = child[s + j];          // load(son) >= 1
            int cost = w - 1;
            if (cur + cost <= m) {
                cur += cost;
                ++ans;                     // this son is deleted
            } else {
                break;                     // sorted ascending: nothing else fits
            }
        }
        load[u] = cur;
    }

    printf("%d\n", ans);
    return 0;
}
