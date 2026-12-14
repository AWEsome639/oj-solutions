/*
 * BalticOI 2013 Day 1 A -- Ball Machine
 * Luogu P6753 / Hydro pid luogu-P6753
 *
 * ------------------------------------------------------------------
 * PROBLEM (as read from the Hydro statement)
 * ------------------------------------------------------------------
 * Rooted tree on nodes 1..N given by the parent of every node (0 = root).
 * Q operations:
 *   "1 num" : drop num balls at the root; print where the LAST one stops.
 *   "2 num" : take the ball sitting on node num away; print how many
 *             balls then roll down.
 * A ball entering a node keeps rolling while some empty place is
 * reachable below it; among several candidates it takes the child whose
 * SUBTREE CONTAINS THE SMALLEST NODE LABEL.
 *
 * ------------------------------------------------------------------
 * DERIVATION
 * ------------------------------------------------------------------
 * Notation.  Sort the children of every node by the minimum label inside
 * their subtree, then number the nodes in DFS PREORDER with that child
 * order; pre[v] is the resulting 1-based index.  Call a node EMPTY when
 * it holds no ball.
 *
 * Lemma 1 (the empty set is ancestor closed).
 *   Balls only ever move downwards, and a ball rests on v only when all
 *   of v's children are already occupied, hence when the whole subtree of
 *   v except v is occupied.  So whenever v is occupied all its
 *   descendants are occupied, i.e. whenever v is empty all its ancestors
 *   are empty.  Write H for the set of empty nodes; H is a rooted subtree
 *   (ancestor closed) and |H| = N - m where m is the number of balls.
 *
 * Lemma 2 (a dropped ball fills the leftmost LEAF of H).
 *   A child c can be entered by a falling ball exactly when c is empty,
 *   because occupancy is descendant closed.  Walking down and always
 *   taking the smallest-subtree-minimum empty child visits exactly the
 *   first empty node of H in preorder that has no empty child, i.e. the
 *   leaf of H with minimum pre[].  The ball stops there and that node
 *   leaves H.
 *
 * Lemma 3 (a deletion moves the hole to the topmost occupied ancestor).
 *   Removing the ball on v leaves a hole at v; the ball on parent(v)
 *   falls in, then the ball on grandparent(v), and so on, until the
 *   parent is empty.  If a is the highest occupied ancestor of v then
 *   every node strictly between a and v keeps a ball, a becomes empty,
 *   and exactly depth[v] - depth[a] balls have rolled.  So the operation
 *   answers depth[v] - depth[a] and inserts a into H.
 *
 * State and operations.  H is kept by
 *   inH[u]   : is u empty,
 *   hole[u]  : how many children of u are empty,
 *   L        : the leaves of H, ordered by pre[]  (a std::set),
 *   up[][]   : binary lifting table on the tree.
 * "1 num"  : num times, pop the minimum of L (that node leaves H), then
 *            decrease hole[parent], and if that parent is now a leaf of H
 *            push it into L.  The last popped node is the answer.
 * "2 v"    : v must be occupied.  Occupancy along a root path is a
 *            contiguous suffix (Lemma 1), so the highest occupied
 *            ancestor a is found by binary lifting in O(log N); the
 *            answer is depth[v] - depth[a]; then a enters H, which means
 *            pushing a into L and erasing parent(a) from L.
 *
 * Both operations touch O(log N) set nodes and do one lifting walk.
 *
 * ------------------------------------------------------------------
 * COMPLEXITY
 * ------------------------------------------------------------------
 * Preprocessing: O(N) traversal + one global sort O(N log N) + lifting
 * table O(N log N).  Every operation: O(log N) (std::set) plus O(log N)
 * binary lifting.  Total O((N + Q) log N) time, O(N log N) memory; for
 * N,Q <= 1e5 that is a few times 1e5 * 17 steps and about 7.2 MB for the
 * lifting table.
 *
 * ------------------------------------------------------------------
 * EDGE CASES
 * ------------------------------------------------------------------
 * - The node whose parent is 0 is the root (exactly one exists).
 * - "2 v" with v empty is invalid input; we print 0 and change nothing.
 * - If "1 num" would place more balls than free places we stop at the
 *   last free place (valid tests never trigger this).
 * ------------------------------------------------------------------
 */

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <set>

using namespace std;

static const int MAXN = 100005;
static const int LOGV = 18;            /* 2^17 = 131072 > 1e5 */

static int N, Q;
static int par[MAXN];
static int subMin[MAXN];               /* smallest label in subtree      */
static int pre[MAXN];                  /* preorder index of a node       */
static int nodeAtPre[MAXN];            /* node owning a preorder index   */
static int dep[MAXN];
static int up[LOGV][MAXN];
static int stA[MAXN], enA[MAXN];       /* unsorted child range in adj[]  */
static int stB[MAXN], enB[MAXN];       /* range sorted by subtree min    */
static int adjA[MAXN], adjB[MAXN];
static int inH[MAXN];                  /* 1 = node is empty              */
static int hole[MAXN];                 /* number of empty children       */
static int order[MAXN], stk[MAXN], ord2[MAXN];

typedef pair<int, int> pr;             /* (preorder index, node)         */
static set<pr> L;                      /* leaves of H, ordered by pre[]  */

/* --------------------------- fast input --------------------------- */
static char inBuf[1 << 20];
static size_t inLen = 0, inPtr = 0;

static inline int readChar(void)
{
    if (inPtr == inLen) {
        inLen = fread(inBuf, 1, sizeof(inBuf), stdin);
        inPtr = 0;
        if (inLen == 0) return -1;
    }
    return (unsigned char)inBuf[inPtr++];
}

static int readInt(void)
{
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x * sign;
}

int main(void)
{
    N = readInt();
    Q = readInt();

    int root = 1;
    for (int i = 1; i <= N; ++i) {
        par[i] = readInt();
        if (par[i] == 0) root = i;
    }

    /* ---- 1. CSR adjacency ------------------------------------------ */
    static int deg[MAXN];
    memset(deg, 0, sizeof(int) * (N + 2));
    for (int i = 1; i <= N; ++i)
        if (i != root) ++deg[par[i]];
    {
        int run = 0;
        for (int i = 1; i <= N; ++i) { stA[i] = run; run += deg[i]; enA[i] = run; }
        static int fillp[MAXN];
        for (int i = 1; i <= N; ++i) fillp[i] = stA[i];
        for (int i = 1; i <= N; ++i)
            if (i != root) adjA[fillp[par[i]]++] = i;
    }

    /* ---- 2. parents before children (iterative) -------------------- */
    int cnto = 0, top = 0;
    stk[top++] = root;
    dep[root] = 0;
    while (top > 0) {
        int u = stk[--top];
        order[cnto++] = u;
        for (int e = stA[u]; e < enA[u]; ++e) {
            int c = adjA[e];
            dep[c] = dep[u] + 1;
            stk[top++] = c;
        }
    }

    /* ---- 3. subtree minima, in reverse of that order --------------- */
    for (int i = cnto - 1; i >= 0; --i) {
        int u = order[i];
        int best = u;
        for (int e = stA[u]; e < enA[u]; ++e) {
            int c = adjA[e];
            if (subMin[c] < best) best = subMin[c];
        }
        subMin[u] = best;
    }

    /* ---- 4. children sorted by subtree minimum --------------------- */
    int m2 = 0;
    for (int i = 1; i <= N; ++i) if (i != root) ord2[m2++] = i;
    sort(ord2, ord2 + m2, [](int a, int b) {
        if (par[a] != par[b]) return par[a] < par[b];
        return subMin[a] < subMin[b];
    });
    {
        int run = 0;
        for (int i = 1; i <= N; ++i) { stB[i] = run; run += deg[i]; enB[i] = run; }
        static int fillp[MAXN];
        for (int i = 1; i <= N; ++i) fillp[i] = stB[i];
        for (int i = 0; i < m2; ++i) adjB[fillp[par[ord2[i]]]++] = ord2[i];
    }

    /* ---- 5. preorder numbering with the sorted child order --------- */
    {
        int sTop = 0, rid = 0;
        stk[sTop++] = root;
        while (sTop > 0) {
            int u = stk[--sTop];
            pre[u] = ++rid;
            nodeAtPre[rid] = u;
            /* push children in reverse so that the first child is popped
               first, which yields a genuine preorder                      */
            for (int e = enB[u] - 1; e >= stB[u]; --e) stk[sTop++] = adjB[e];
        }
    }

    /* ---- 6. binary lifting ----------------------------------------- */
    for (int i = 1; i <= N; ++i) up[0][i] = (i == root) ? 0 : par[i];
    for (int j = 1; j < LOGV; ++j)
        for (int v = 1; v <= N; ++v)
            up[j][v] = up[j - 1][up[j - 1][v]];

    /* ---- 7. initial state: every node empty ------------------------ */
    memset(inH, 0, sizeof(int) * (N + 2));
    for (int i = 1; i <= N; ++i) {
        inH[i] = 1;
        hole[i] = deg[i];
        if (deg[i] == 0) L.insert(pr(pre[i], i));
    }

    /* ---- 8. operations --------------------------------------------- */
    static char outBuf[1 << 16];
    int outLen = 0;
    for (int qi = 0; qi < Q; ++qi) {
        int opt = readInt();
        int num = readInt();
        int ans = 0;
        if (opt == 1) {
            for (int k = 0; k < num; ++k) {
                if (L.empty()) break;              /* no free place left  */
                int u = L.begin()->second;
                L.erase(L.begin());
                inH[u] = 0;
                int p = par[u];
                if (p != 0) {
                    if (--hole[p] == 0 && inH[p]) L.insert(pr(pre[p], p));
                }
                ans = u;                           /* last ball's place   */
            }
        } else {
            int v = num;
            if (inH[v]) {
                ans = 0;                           /* invalid: no ball    */
            } else {
                int cur = v;
                for (int j = LOGV - 1; j >= 0; --j) {
                    int a = up[j][cur];
                    if (a != 0 && !inH[a]) cur = a;
                }
                ans = dep[v] - dep[cur];
                /* cur leaves the occupied part and becomes a hole */
                inH[cur] = 1;
                int p = par[cur];
                if (p != 0) {
                    L.erase(pr(pre[p], p));        /* p is no longer a leaf */
                    ++hole[p];
                }
                L.insert(pr(pre[cur], cur));
            }
        }
        char tmp[16];
        int t = 0;
        if (ans == 0) tmp[t++] = '0';
        while (ans > 0) { tmp[t++] = (char)('0' + ans % 10); ans /= 10; }
        while (t > 0) {
            outBuf[outLen++] = tmp[--t];
            if (outLen == (int)sizeof(outBuf)) { fwrite(outBuf, 1, outLen, stdout); outLen = 0; }
        }
        outBuf[outLen++] = '\n';
        if (outLen == (int)sizeof(outBuf)) { fwrite(outBuf, 1, outLen, stdout); outLen = 0; }
    }
    if (outLen > 0) fwrite(outBuf, 1, outLen, stdout);

    return 0;
}
