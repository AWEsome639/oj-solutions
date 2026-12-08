/*
 * LOJ #3265  "USACO 2020.2 Platinum / Delegation"
 * -----------------------------------------------------------------
 * Restated problem: a tree with N vertices (2 <= N <= 1e5).  Partition
 * all N-1 edges into simple paths (every edge in exactly one path).
 * A path's length is its number of edges.  Maximise K = the minimum
 * path length.  Output K.  checker = lines, 2000 ms, 256 MiB.
 *
 * Algorithm: binary search on K + bottom-up greedy feasibility.
 * -----------------------------------------------------------------
 * Root the tree at 1 and process vertices bottom-up.  For a fixed K,
 * ret[v] = the largest length of an "open" segment that starts at v,
 * goes down into one child subtree and will be continued through the
 * edge (parent(v), v); ret[v] = 0 means nothing hangs below v.
 *
 * For a child u of v put b(u) = ret[u] + 1: the length of the path
 * that starts at v, goes through edge (v,u) and stops at the endpoint
 * chosen inside u's subtree.  Let B = { b(u) }.
 *
 * At v each b in B is resolved in exactly one of three ways:
 *   (P) paired with another b' -- the two segments are joined through
 *       v into one complete path of length b + b', needs b + b' >= K;
 *   (S) left single -- the segment is already a complete path that
 *       ends at v, needs b >= K;
 *   (U) continued upward through v's parent edge, taken by at most
 *       one b, which becomes ret[v].
 * The root has no (U).  Every other vertex may use (U) or not; if it
 * does not, ret[v] = 0 and the parent edge alone is the b of v seen
 * from above (which the parent may pair, leave single, or continue).
 *
 * coverable(A): can a sorted multiset A be covered by pairs (sum >= K)
 * and singles (value >= K)?  Only elements < K are forced to pair.
 * Pair them greedily smallest-with-largest while the sum allows it;
 * every element < K that cannot find a small partner must consume one
 * element >= K.  This greedy maximises the number of small-small
 * pairs, hence is exact (exchange argument: if the current smallest
 * cannot pair with the current largest small, it cannot pair with any
 * small at all).
 *
 * For a vertex v:
 *   - root: feasible iff coverable(B).
 *   - non-root: try to pass one b upward, i.e. choose i with
 *     coverable(B \ {B[i]}) and set ret[v] = B[i]; among all feasible
 *     i take the LARGEST B[i] (a larger ret[v] never hurts the parent:
 *     the parent only needs some pairing/single assignment, and every
 *     constraint there is a lower bound on sums or values, so raising
 *     one input keeps any valid assignment valid).  If no removal is
 *     possible, ret[v] = 0 is allowed only when coverable(B) holds,
 *     otherwise the vertex is infeasible.
 *
 * Monotonicity of the removal predicate: for i < j the multiset
 * B \ {B[i]} is element-wise >= the multiset B \ {B[j]}, and
 * coverable() is monotone under element-wise increase.  Hence the
 * feasible removal indices form a prefix of the sorted order and the
 * largest one is found by binary search (also gives O(m log m) per
 * vertex of m children; sum of m is N-1).
 *
 * Complexity: O(N log N) per feasibility test, O(log N) tests =>
 * O(N log^2 N) time, O(N) memory.  Implementation is non-recursive
 * (BFS order processed in reverse) so a 1e5-deep chain is safe.
 * Pure ASCII, standard C++14.
 */
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;

static int N;
static vector<int> g[MAXN];
static int par[MAXN];
static int ord[MAXN];
static int val[MAXN];
static vector<int> buf;

/*
 * Is the sorted multiset a, with position skip removed (skip < 0:
 * remove nothing), coverable by pairs with sum >= K and singles with
 * value >= K?  Elements >= K may always stay single; elements < K are
 * forced to pair.  Pair the smallest remaining forced element with
 * the largest remaining forced element when their sum reaches K,
 * otherwise it must consume one element >= K.
 */
static bool coverable_skip(const vector<int>& a, int skip, int K) {
    int m = (int)a.size();
    int p = (int)(lower_bound(a.begin(), a.end(), K) - a.begin());
    int i = 0, j = p - 1, need = 0;
    while (i < j) {
        if (i == skip) { ++i; continue; }
        if (j == skip) { --j; continue; }
        if (a[i] + a[j] >= K) { ++i; --j; }
        else { ++need; ++i; }
    }
    if (i == j && i != skip) ++need;
    int larges = (m - p) - (skip >= p && skip < m ? 1 : 0);
    return need <= larges;
}

static bool coverable(const vector<int>& a, int K) {
    return coverable_skip(a, -1, K);
}

/*
 * Largest index i such that coverable(a \ {a[i]}), or -1 if none.
 * The predicate is a prefix of the sorted order (see header), so the
 * binary search is valid.
 */
static int best_removal(const vector<int>& a, int K) {
    int m = (int)a.size();
    if (m == 0) return -1;
    if (coverable_skip(a, m - 1, K)) return m - 1;
    int lo = 0, hi = m - 2, best = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (coverable_skip(a, mid, K)) { best = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return best;
}

static bool feasible(int K) {
    for (int idx = N - 1; idx >= 0; --idx) {
        int v = ord[idx];
        buf.clear();
        for (size_t e = 0; e < g[v].size(); ++e) {
            int u = g[v][e];
            if (u == par[v]) continue;
            buf.push_back(val[u] + 1);
        }
        sort(buf.begin(), buf.end());
        int m = (int)buf.size();

        if (idx == 0) {                       /* root: no upward edge */
            if (!coverable(buf, K)) return false;
        } else if (m > 0) {
            int best = best_removal(buf, K);
            if (best >= 0) {
                val[v] = buf[best];
            } else if (coverable(buf, K)) {
                val[v] = 0;                   /* nothing left to pass up */
            } else {
                return false;
            }
        } else {
            val[v] = 0;                       /* leaf */
        }
    }
    return true;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 1; i <= N; ++i) g[i].clear();
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    if (N <= 1) { printf("0\n"); return 0; }

    /* BFS order from root 1, parents recorded. */
    int head = 0, tail = 0;
    par[1] = 0;
    ord[tail++] = 1;
    while (head < tail) {
        int v = ord[head++];
        for (size_t e = 0; e < g[v].size(); ++e) {
            int u = g[v][e];
            if (u == par[v]) continue;
            par[u] = v;
            ord[tail++] = u;
        }
    }
    if (tail != N) { printf("0\n"); return 0; }   /* unreachable: tree */

    int lo = 1, hi = N - 1, ans = 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(mid)) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%d\n", ans);
    return 0;
}
