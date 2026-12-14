/* Hydro pid luogu-P3629  [APIO2010] Patrol
 * Pure ASCII / C++14 / scanf only. No hand-written fread.
 *
 * MODEL
 * -----
 * The tree has n-1 unit edges. Without new roads the car must walk every
 * edge twice (go down, come back): cost = 2*(n-1).  Adding one road (a,b)
 * closes the cycle  path(a,b) + road(a,b).  Walking that cycle once instead
 * of retracing makes every tree edge of path(a,b) be used once instead of
 * twice, so the saving is d(a,b) - 1 and the road itself costs 1.
 * Therefore  cost = 2*(n-1) - d(a,b) + 1  for K = 1.
 *
 * For K = 2 with chords (a1,b1),(a2,b2): a closed walk must use every chord
 * exactly once and every tree edge at least once.  Closed walk => every
 * vertex has even degree.  Chords contribute odd degree at their endpoints,
 * so the tree edges that are walked ONCE form exactly the T-join of the set
 * of odd chord endpoints.  In a tree that T-join is unique and equals the
 * symmetric difference P1 xor P2 of the two tree paths.  Hence
 *   cost = 2*(n-1) - |P1 xor P2| + 2 = 2*(n-1) - (d1 + d2 - 2*overlap) + 2.
 *
 * OPTIMISATION
 * ------------
 * K = 1 : d1 = tree diameter, answer = 2*(n-1) - d1 + 1.
 * K = 2 : an optimum exists whose first path is a diameter (exchange
 *         argument: replacing P1 by a diameter never decreases
 *         |P1 xor P2|).  Fix one diameter, put weight -1 on its edges and
 *         +1 elsewhere.  Then for any path P2
 *             |P1 xor P2| = d1 + (len(P2) - 2*|P2 cap P1|)
 *         so we need the maximum path sum in the tree with -1/+1 weights,
 *         where the empty path (a road from a village to itself, allowed by
 *         the statement) gives 0.  A standard tree DP in O(n) does it:
 *         down[u] = max(0, max over children c of w(u,c) + down[c])
 *         best    = max over u of (largest two child contributions)  (>= 0)
 *         answer  = 2*(n-1) - d1 - best + 2.
 *
 * All traversals are iterative (explicit BFS queue / reverse BFS order),
 * so a 1e5-deep chain cannot overflow the call stack.
 */

#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static const int MAXE = 2 * MAXN;

static int n, K;
static int head[MAXN], nxt[MAXE], to[MAXE], wt[MAXE], ecnt;
static int par[MAXN], pare[MAXN], distv[MAXN];
static int que[MAXN], order[MAXN];
static long long downv[MAXN];

static void addEdge(int u, int v) {
    to[ecnt] = v;
    wt[ecnt] = 1;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

/* Iterative BFS rooted at s: fills distv / par / pare, leaves the BFS
 * order in que[0..n-1].  Returns one of the farthest vertices from s. */
static int bfs(int s) {
    for (int i = 1; i <= n; i++) {
        distv[i] = -1;
        par[i] = 0;
        pare[i] = -1;
    }
    int qh = 0, qt = 0;
    que[qt++] = s;
    distv[s] = 0;
    int far = s;
    while (qh < qt) {
        int u = que[qh++];
        if (distv[u] > distv[far]) far = u;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (distv[v] == -1) {
                distv[v] = distv[u] + 1;
                par[v] = u;
                pare[v] = e;
                que[qt++] = v;
            }
        }
    }
    return far;
}

int main() {
    if (scanf("%d %d", &n, &K) != 2) return 0;
    for (int i = 1; i <= n; i++) head[i] = -1;
    ecnt = 0;
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        addEdge(a, b);
        addEdge(b, a);
    }

    /* two-sweep diameter on a unit-weight tree (correct for trees). */
    int u = bfs(1);
    int v = bfs(u);
    int d1 = distv[v];

    /* negate the edges of the found diameter path. */
    for (int x = v; x != u; x = par[x]) {
        int e = pare[x];
        wt[e] = -1;
        wt[e ^ 1] = -1;   /* edge pairs are stored as (2i, 2i+1) */
    }

    long long base = 2LL * (n - 1);

    if (K == 1) {
        printf("%lld\n", base - d1 + 1);
        return 0;
    }

    /* re-root at 1: topological (BFS) order + parent pointers for the DP. */
    bfs(1);
    for (int i = 0; i < n; i++) order[i] = que[i];

    long long best = 0;   /* empty path / self-loop road is allowed */
    for (int i = n - 1; i >= 0; i--) {   /* children before parents */
        int x = order[i];
        long long t1 = 0, t2 = 0;        /* two best child arms, clamped */
        for (int e = head[x]; e != -1; e = nxt[e]) {
            int y = to[e];
            if (y == par[x]) continue;
            long long c = (long long)wt[e] + downv[y];
            if (c > t1) {
                t2 = t1;
                t1 = c;
            } else if (c > t2) {
                t2 = c;
            }
        }
        downv[x] = t1;
        if (t1 + t2 > best) best = t1 + t2;
    }

    printf("%lld\n", base - d1 - best + 2);
    return 0;
}
