/*  hydro.ac pid 5610  ==  luogu#P1552 [APIO2012] Di Shi (dispatch)
 *
 *  Task
 *  ----
 *  A gang of N ninjas is a rooted tree: ninja i has boss B[i], salary C[i]
 *  and leadership L[i], with 0 <= B[i] < i, C[i] <= M, L[i] <= 1e9.
 *  We may dispatch any set S of ninjas and pay sum(C[i] for i in S) <= M.
 *  One ninja u is the manager and must be able to send orders to every
 *  dispatched ninja; orders only travel from a boss to his direct
 *  subordinates, therefore S must be a subset of subtree(u).
 *  Satisfaction = |S| * L[u].   Maximise it over all managers u.
 *
 *  Derivation
 *  ----------
 *  For a fixed u the best set is clearly the cheapest |S| salaries inside
 *  subtree(u): if a feasible set of size s exists, the s cheapest elements
 *  of the subtree also have sum <= M.  So
 *        best(u) = max s such that (sum of the s smallest salaries in
 *                                   subtree(u)) <= M,
 *  and the answer is max over u of best(u) * L[u].
 *
 *  Computing that for every u: keep, for each u, a max-heap H(u) holding a
 *  "candidate" multiset of subtree(u) salaries, together with
 *      sum(u) = total salary in H(u),  cnt(u) = |H(u)|.
 *  Process the nodes in DECREASING index order.  Because B[i] < i, every
 *  descendant of i has index > i, hence when we reach i all of its children
 *  have already finished and pushed their heaps into it -- the node order is
 *  a valid bottom-up topological order and no recursion/DFS on the tree is
 *  needed at all (a 1e5-long chain must not be walked recursively).
 *
 *  At node u, after the children's heaps are merged in and C[u] is added,
 *  delete the maximum repeatedly while sum(u) > M.  Two facts make this
 *  correct for every ancestor too:
 *    (1) after the loop sum(u) <= M and the remaining multiset is exactly the
 *        cnt(u) cheapest salaries of subtree(u) (we only ever threw away the
 *        current maximum);
 *    (2) cnt(u) is optimal: the last deleted element x had
 *        sum(after loop) + x > M, and every deleted element is >= x, so the
 *        cnt(u)+1 cheapest salaries already cost more than M -> no feasible
 *        set of that size exists.
 *  A deleted element is never needed by an ancestor either: it is >= every
 *  surviving element of the same subtree while the survivors already fit in
 *  M, so it can always be replaced by a no-more-expensive survivor.
 *
 *  Mergeable heap choice
 *  ---------------------
 *  Leftist (max) heap with the null-path-length invariant dis(left) >=
 *  dis(right).  merge(a,b) walks the right spine only, whose length is
 *  O(log n), so a merge costs O(log n) time and the recursion depth of
 *  merge itself is O(log n) (<= ~17 for n = 1e5), no stack risk.  Every
 *  element is deleted at most once overall, so the total cost is
 *  O((N + #deletions) log N) = O(N log N).
 *
 *  Implementation notes: values that can exceed 2^31 are sum (<= 1e14 while
 *  a node is still collecting children) and the answer (<= 1e14); both use
 *  64-bit.  Input is read with scanf, output is a single line.
 */
#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXN = 100005;

static int lc[MAXN], rc[MAXN];   /* left / right child in the leftist heap  */
static int npl[MAXN];            /* null path length, npl[0] = 0            */
static long long keyv[MAXN];     /* salary, the heap key (max-heap)         */
static int par[MAXN];            /* boss, 0 means root of a tree            */
static long long leadv[MAXN];    /* leadership                              */
static int root[MAXN];           /* current heap root of the node's subtree */
static long long hsum[MAXN];     /* sum of salaries inside that heap        */
static int hcnt[MAXN];           /* number of elements inside that heap     */

/* Merge two leftist heaps, return the new root. Recursion depth = length of
   the right spine = O(log n) thanks to the npl invariant. */
static int mergeH(int x, int y) {
    if (!x || !y) return x ? x : y;
    if (keyv[x] < keyv[y]) { int t = x; x = y; y = t; }  /* keep max on top */
    rc[x] = mergeH(rc[x], y);
    if (npl[lc[x]] < npl[rc[x]]) { int t = lc[x]; lc[x] = rc[x]; rc[x] = t; }
    npl[x] = npl[rc[x]] + 1;
    return x;
}

int main() {
    int n;
    long long M;
    if (scanf("%d %lld", &n, &M) != 2) return 0;

    for (int i = 1; i <= n; ++i) {
        int b;
        long long c, l;
        if (scanf("%d %lld %lld", &b, &c, &l) != 3) return 0;
        par[i] = b;
        keyv[i] = c;
        leadv[i] = l;
        lc[i] = rc[i] = 0;
        npl[i] = 1;
        root[i] = i;
        hsum[i] = c;
        hcnt[i] = 1;
    }

    long long ans = 0;
    /* Decreasing index order is a bottom-up order because B[i] < i. */
    for (int i = n; i >= 1; --i) {
        int r = root[i];
        /* Drop the most expensive ninjas until the budget fits. */
        while (hsum[i] > M && r) {
            hsum[i] -= keyv[r];
            --hcnt[i];
            int nxt = mergeH(lc[r], rc[r]);
            lc[r] = rc[r] = 0;   /* detach the deleted node */
            npl[r] = 1;
            r = nxt;
        }
        root[i] = r;

        long long cand = leadv[i] * (long long)hcnt[i];
        if (cand > ans) ans = cand;

        if (par[i] > 0) {            /* push the finished heap to the boss */
            int p = par[i];
            root[p] = mergeH(root[p], root[i]);
            hsum[p] += hsum[i];
            hcnt[p] += hcnt[i];
        }
    }

    printf("%lld\n", ans);
    return 0;
}
