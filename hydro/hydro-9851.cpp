/* Hydro 9851 = luogu#P5829 [template] failure tree (KMP border tree + LCA)
 *
 * TASK
 *   String s (1-indexed, |s| = n <= 1e6), m <= 1e5 queries (p,q).
 *   Border(s) = { pre_i : 1 <= i < |s| and pre_i == suf_i }.
 *   For every query print the length of the LONGEST COMMON BORDER of the
 *   prefix pre_p and the prefix pre_q (0 if none).
 *
 * 1) BORDER CHAIN OF ONE PREFIX
 *   pi[k] = length of the longest proper border of pre_k, pi[1] = 0.
 *   Fact: Border(pre_k) = { pi[k], pi[pi[k]], pi[pi[pi[k]]], ... , 0 } \ {0}?  No:
 *   it is exactly the chain pi[k], pi^2[k], ... stopped at the first 0, and we
 *   keep 0 as a sentinel node (empty string) but never print it.
 *   Why: if a length L < k is a border of pre_k, then pre_{pi[k]} has pre_L as a
 *   suffix, so L is a proper border of pre_{pi[k]}; conversely every border of
 *   pre_{pi[k]} is a border of pre_k. Induction on k.
 *
 * 2) BORDER TREE
 *   Build a tree on nodes 0..n: parent(k) = pi[k], root = node 0 (empty prefix).
 *   By (1) the borders of pre_k are exactly the PROPER ancestors of node k
 *   (pi[k], pi^2[k], ..., 0), i.e. ancestors of k minus k itself.
 *   NOTE parent(k) = pi[k] < k, so every child has a LARGER index than its
 *   parent. This lets us build the whole structure by pure index sweeps,
 *   no recursion at all (important for n = 1e6: recursion depth would be 1e6).
 *
 * 3) THE QUERY IS AN LCA
 *   answer(p,q) = max( Anc*(p) cap Anc*(q) ), Anc*(x) = proper ancestors of x.
 *   Let L = lca(p,q) in the border tree.
 *     - L not in {p,q}: L is a common proper ancestor and every common ancestor
 *       is an ancestor of both p and q, hence at depth <= depth(L). answer = L.
 *     - L = p != q (p is a proper ancestor of q): Anc*(p) is contained in
 *       Anc*(q), so answer = deepest proper ancestor of p = pi[p]. And since
 *       pi[q] is the parent of q it lies in the subtree of p (or equals p), so
 *       lca(pi[p], pi[q]) = pi[p], which equals answer again.
 *     - p == q: lca(pi[p], pi[p]) = pi[p] = longest border of pre_p. Same again.
 *   => unifying all cases:  answer = lca(pi[p], pi[q]).
 *   (Using lca(p,q) directly is the classic pitfall: it answers p when p is a
 *   border of pre_q, but a border must be a PROPER prefix.)
 *
 * 4) LCA BY HEAVY-LIGHT DECOMPOSITION, NO DFS
 *   Descending sweep k = n..1 accumulates subtree sizes sz[] (children have
 *   larger indices, so they are finished before their parent) and picks the
 *   heavy child. Ascending sweep k = 1..n sets depth[k] = depth[pi[k]] + 1 and
 *   head[k] = head[pi[k]] if k is the heavy child of pi[k], else k. Then a
 *   standard chain-climbing LCA answers one query in O(log n).
 *
 * COMPLEXITY: O(n + m log n) time, O(n) memory (6 int arrays + 1 char array).
 *
 * C++14, pure ASCII, scanf, no hand-written fread.
 */
#include <cstdio>
#include <cstring>

static const int MAXN = 1000005;

static char s[MAXN];      /* s[1..n] is the string */
static int  pi[MAXN];     /* longest proper border of s[1..k] */
static int  sz[MAXN];     /* subtree size in the border tree */
static int  heavy[MAXN];  /* heavy child, 0 = none */
static int  head[MAXN];   /* head of the heavy path */
static int  dep[MAXN];    /* depth in the border tree, dep[0] = 0 */
static char outbuf[1 << 20];
static int  outpos = 0;

static void putInt(int x) {
    char tmp[12];
    int t = 0;
    if (x == 0) tmp[t++] = '0';
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf[outpos++] = tmp[--t];
    outbuf[outpos++] = '\n';
    if (outpos > (1 << 20) - 16) {
        fwrite(outbuf, 1, (size_t)outpos, stdout);
        outpos = 0;
    }
}

/* LCA in the border tree: climb the chain whose head is deeper. */
static int lca(int u, int v) {
    while (head[u] != head[v]) {
        if (dep[head[u]] < dep[head[v]]) { int t = u; u = v; v = t; }
        u = pi[head[u]];   /* step above the current chain head */
    }
    return dep[u] < dep[v] ? u : v;
}

int main(void) {
    if (scanf("%1000000s", s + 1) != 1) return 0;
    int n = (int)strlen(s + 1);

    /* --- 1. KMP failure function, iterative --- */
    pi[1] = 0;
    for (int k = 2; k <= n; ++k) {
        int j = pi[k - 1];
        while (j > 0 && s[j + 1] != s[k]) j = pi[j];
        if (s[j + 1] == s[k]) ++j;
        pi[k] = j;
    }

    /* --- 2. subtree sizes + heavy child, descending sweep --- */
    for (int i = 0; i <= n; ++i) sz[i] = 1;
    for (int k = n; k >= 1; --k) {
        int p = pi[k];
        sz[p] += sz[k];
        if (heavy[p] == 0 || sz[k] > sz[heavy[p]]) heavy[p] = k;
    }

    /* --- 3. depth + chain heads, ascending sweep (pi[k] < k) --- */
    dep[0] = 0;
    head[0] = 0;
    for (int k = 1; k <= n; ++k) {
        int p = pi[k];
        dep[k] = dep[p] + 1;
        head[k] = (heavy[p] == k) ? head[p] : k;
    }

    /* --- 4. queries --- */
    int m;
    if (scanf("%d", &m) != 1) m = 0;
    for (int i = 0; i < m; ++i) {
        int p, q;
        if (scanf("%d%d", &p, &q) != 2) break;
        putInt(lca(pi[p], pi[q]));
    }
    if (outpos > 0) fwrite(outbuf, 1, (size_t)outpos, stdout);
    return 0;
}
