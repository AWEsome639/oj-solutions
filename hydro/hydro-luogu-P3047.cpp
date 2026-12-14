// luogu-P3047 [USACO12FEB] Nearby Cows G
// Task: for every vertex i, print the total number of cows that can reach i
//       using at most K edges (including the cows standing at i itself).
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// The graph is a tree (N vertices, N-1 roads, unique path between any pair).
// Let dist(u,v) be the number of edges on the unique path.  We need
//        ans[u] = sum over v with dist(u,v) <= K of c[v].
// A direct computation is O(N^2).  The tree structure lets us split every
// answer into a "subtree" part and an "outside" part and reuse both.
//
// Root the tree at vertex 1.
//
// STEP 1 (bottom-up).  Define
//        down[u][j] = sum of c[v] for v in subtree(u) with dist(u,v) = j.
// Because every vertex of subtree(u) other than u lies in the subtree of
// exactly one child, and dist(u,v) = dist(child,v) + 1 there, we get
//        down[u][0] = c[u]
//        down[u][j] = sum over children v of down[v][j-1]        (j >= 1)
// This is a plain post-order DP; children before parents.
//
// STEP 2 (top-down, the re-rooting step).  Define
//        f[u][j] = sum of c[v] over ALL v with dist(u,v) = j.
// For the root, "outside" does not exist, so f[1][j] = down[1][j].
//
// Take a child u of p.  A vertex at distance j from u is either
//   (a) inside subtree(u): contributes down[u][j], or
//   (b) outside subtree(u): then it is at distance j-1 from p and it is NOT
//       inside subtree(u).  f[p][j-1] counts all of them plus the ones inside
//       subtree(u) that are at distance j-1 from p; those have distance
//       (j-1)-1 = j-2 from u, i.e. exactly down[u][j-2].
// Hence
//        f[u][j] = down[u][j] + f[p][j-1] - down[u][j-2]      (j >= 2)
// and for j = 1 the subtracted term is down[u][-1] = 0, so the same formula
// holds with down[u][-1] treated as 0:
//        f[u][1] = down[u][1] + f[p][0] = down[u][1] + c[p].
// (f[p][0] is c[p] for every p, because distance 0 means p itself.)
//
// STEP 3.  ans[u] = sum_{j=0..K} f[u][j].
//
// The dangerous part is exactly the "-down[u][j-2]" term: writing j-1 there
// double counts the deepest subtree layer of u.  See the test report; that is
// the injected-bug negative control.
//
// ---------------------------------------------------------------------------
// Complexity  O(N*K) time, O(N*K) memory, N <= 1e5, K <= 20  ->  ~2.1e6 cells
// Implementation notes
//   * iterative BFS order instead of recursion: a 1e5-long chain would blow
//     the call stack otherwise.
//   * values fit in int: at most N*c_max = 1e5*1000 = 1e8 < 2^31-1.
//   * forward-star adjacency keeps the graph in O(N) memory.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static const int MAXK = 21;                 // K <= 20, so 21 buckets
static const int W = MAXK;

static int N, K;

// ---- fast input ----------------------------------------------------------
static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, 1 << 16, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ---- graph ---------------------------------------------------------------
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt = 0;
static void addEdge(int u, int v) {
    to[++ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
}

// ---- DP tables -----------------------------------------------------------
static int cow[MAXN];
static int par[MAXN];
static int order[MAXN];                     // BFS order, parents before children
static int down[MAXN * W];
static int best[MAXN * W];                  // f[] in the derivation above
static int ansv[MAXN];                      // final answer per vertex

int main() {
    N = readInt();
    K = readInt();
    if (N <= 0) return 0;
    for (int i = 1; i < N; i++) {
        int u = readInt(), v = readInt();
        addEdge(u, v);
        addEdge(v, u);
    }
    for (int i = 1; i <= N; i++) cow[i] = readInt();

    // ---- BFS from root 1: build order[] and par[] -----------------------
    int qh = 0, qt = 0;
    par[1] = 0;
    order[qt++] = 1;
    while (qh < qt) {
        int u = order[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;      // tree: only the parent is already seen
            par[v] = u;
            order[qt++] = v;
        }
    }

    // ---- STEP 1: down[u][j], children first -----------------------------
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        int *b = down + u * W;
        b[0] = cow[u];
        for (int j = 1; j <= K; j++) b[j] = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            const int *c = down + v * W;
            for (int j = 1; j <= K; j++) b[j] += c[j - 1];
        }
    }

    // ---- STEP 2 + 3: re-root, parents first -----------------------------
    // NOTE: this loop walks order[], i.e. BFS order, NOT vertex order.
    // The answers must be printed in vertex order 1..N, so they are stored in
    // ansv[] first and printed by a separate loop below.  (Beware: printing
    // inside this loop silently permutes the output lines -- the official
    // sample catches that immediately.)
    for (int i = 0; i < N; i++) {
        int u = order[i];
        int *r = best + u * W;
        if (u == 1) {
            const int *d = down + u * W;
            for (int j = 0; j <= K; j++) r[j] = d[j];
        } else {
            int p = par[u];
            const int *rp = best + p * W;
            const int *d = down + u * W;
            r[0] = cow[u];                  // distance 0: only u itself
            for (int j = 1; j <= K; j++) {
                int sub = (j >= 2) ? d[j - 2] : 0;   // remove double-counted layer
                r[j] = d[j] + rp[j - 1] - sub;
            }
        }
        int s = 0;
        for (int j = 0; j <= K; j++) s += r[j];
        ansv[u] = s;
    }

    // ---- output in vertex order ----------------------------------------
    for (int u = 1; u <= N; u++) {
        int s = ansv[u];
        char out[16];
        int n = 0;
        if (s == 0) out[n++] = '0';
        while (s > 0) { out[n++] = (char)('0' + s % 10); s /= 10; }
        char line[20];
        int m = 0;
        while (n > 0) line[m++] = out[--n];
        line[m++] = '\n';
        fwrite(line, 1, m, stdout);
    }
    return 0;
}
