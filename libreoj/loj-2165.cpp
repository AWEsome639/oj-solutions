// LibreOJ 2165 -- "POI2011 R3" Dynamite
// displayId 2165, api id 2165, checker = lines (case sensitive), 1000 ms / 256 MiB
//
// Problem
//   A cave system is a tree on n nodes; n-1 corridors, every pair connected by
//   a unique path. Some nodes contain dynamite. Fuses are laid along every
//   corridor; a fuse takes exactly one unit of time per corridor. Fire is lit
//   at the fuse crossing point of m chosen nodes (time 0). Dynamite explodes
//   the instant fire reaches its node. Minimise the time when every dynamite
//   has exploded.
//
//   Equivalently: pick m centres; a fixed radius T is feasible iff every
//   dynamite node is at distance <= T from some centre. Minimise T.
//
// Algorithm: binary search the answer + O(n) greedy feasibility check.
//   Root the tree at node 1, get a BFS order, process nodes in reverse order.
//     f[u] = distance from u to the nearest centre already placed inside
//            subtree(u)        (INF if there is none)
//     g[u] = distance from u to the farthest dynamite of subtree(u) that is
//            not covered yet (-INF if there is none)
//   At node u (children already merged into f[u], g[u]):
//     1) if u holds dynamite: g[u] = max(g[u], 0).
//     2) if g[u] >= 0 and f[u] + g[u] <= T: that nearest centre covers every
//        not-yet-covered dynamite of subtree(u) (the path from the centre to
//        any such dynamite passes through u, so its length is at most
//        f[u] + g[u] <= T); therefore g[u] = -INF.
//     3) if g[u] == T: the deepest uncovered dynamite of subtree(u) lies
//        exactly T below u, and it can only be covered by a centre inside
//        subtree(u) (a centre outside would be more than T away because the
//        path leaves subtree(u) through u). Node u is the highest node that
//        still covers it, hence the optimal place: ++cnt, f[u] = 0,
//        g[u] = -INF.
//     4) push (f[u] + 1, g[u] + 1) to the parent.
//   After the root has been processed, one centre at the root covers every
//   still uncovered dynamite (they all are <= g[root] < T from the root), so
//   add one centre if g[root] >= 0.
//   The radius is feasible iff the number of centres is at most m.
//
// Why the greedy is optimal (exchange argument).
//   Let x be the deepest not-yet-covered dynamite and let u be its ancestor at
//   distance T (or the root when depth(x) < T). Any centre y covering x has
//   dist(x, y) <= T, so LCA(x, y) is at distance <= T from x, i.e. it lies
//   inside subtree(u); therefore y lies inside subtree(u) as well. Replace y
//   by u. Every dynamite z covered by y is still covered by u:
//     * z outside subtree(u): the path z -> y runs through u, hence
//       dist(u, z) = dist(y, z) - dist(u, y) <= T;
//     * z inside subtree(u): dist(u, z) = depth(z) - depth(u)
//       <= depth(x) - depth(u) = T, because x is the deepest uncovered
//       dynamite of the whole tree.
//   So some optimal solution contains u; deleting the dynamite covered by u
//   and repeating the same argument gives the minimal number of centres.
//   Step 3) of the scan is exactly this choice: g[u] == T says that the
//   deepest uncovered dynamite of subtree(u) is T below u, and because the
//   scan is bottom-up no deeper uncovered dynamite exists anywhere else.
//
//   Note: keeping only the maximum in g[] is safe. If the farthest uncovered
//   dynamite of a subtree is farther than a nearer one, then every centre that
//   covers the farthest one also covers all nearer ones (a centre sits above
//   the subtree, so distances to it are monotone in depth), and when step 2
//   clears g[u] it clears all of them.
//
// Complexity: O(n log n) time (binary search over [0, n], 19 rounds at
//   n = 3e5), O(n) memory.
//
// Pits handled here:
//   * n = 3e5 -- the tree is walked with an explicit BFS order, no recursion,
//     so the stack cannot overflow.
//   * int>>b with b >= 32 is never used; no shifts at all.
//   * no silent clamping: the binary search upper bound n is provably
//     feasible (one centre at the root covers every node, dist <= n-1 <= n).

#include <cstdio>
#include <cstring>

static const int MAXN = 300005;
static const int INF = 0x3f3f3f3f;

static int n, m;
static int dyn[MAXN];
static int head[MAXN], nxt[2 * MAXN], tov[2 * MAXN], ec;
static int par[MAXN], ord[MAXN];
static int f[MAXN], g[MAXN];

// ---------------------------------------------------------------- input ---
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int readChar(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt(void) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readChar(); }
    return x;
}

static inline void addEdge(int u, int v) {
    tov[ec] = v; nxt[ec] = head[u]; head[u] = ec++;
}

// ------------------------------------------------------------ decision ----
static bool feasible(int T) {
    int cnt = 0;
    for (int i = 1; i <= n; ++i) { f[i] = INF; g[i] = -INF; }

    for (int i = n - 1; i >= 0; --i) {
        int u = ord[i];

        if (dyn[u] && g[u] < 0) g[u] = 0;              // dynamite at u itself

        if (g[u] >= 0 && f[u] + g[u] <= T) g[u] = -INF; // nearest centre covers all

        if (g[u] == T) {                                // must place a centre here
            ++cnt;
            if (cnt > m) return false;
            f[u] = 0;
            g[u] = -INF;
        }

        if (i > 0) {                                    // push to parent
            int p = par[u];
            if (f[u] < INF && f[u] + 1 < f[p]) f[p] = f[u] + 1;
            if (g[u] > -INF && g[u] + 1 > g[p]) g[p] = g[u] + 1;
        }
    }

    if (g[ord[0]] >= 0) ++cnt;                          // centre at the root
    return cnt <= m;
}

int main(void) {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; ++i) dyn[i] = readInt();

    memset(head, -1, sizeof(head));
    ec = 0;
    for (int i = 1; i < n; ++i) {
        int a = readInt(), b = readInt();
        addEdge(a, b);
        addEdge(b, a);
    }

    // BFS order from node 1 (iterative, no recursion depth risk).
    int qh = 0, qt = 0;
    par[1] = 0;
    ord[qt++] = 1;
    while (qh < qt) {
        int u = ord[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = tov[e];
            if (v == par[u]) continue;
            par[v] = u;
            ord[qt++] = v;
        }
    }

    int lo = 0, hi = n;                                 // hi is always feasible
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%d\n", lo);
    return 0;
}
