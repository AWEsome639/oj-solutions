// LOJ #2502 "NOIP2014" Looking for the Road.
// displayId == API id == 2502 (verified via getProblem: meta.id == meta.displayId).
//
// ---------------------------------------------------------------------------
// Statement (short)
//   Directed graph G, n vertices, m unit-length edges (multi-edges and
//   self-loops allowed).  Given s and t, find a shortest path s -> t such
//   that EVERY vertex u on the path satisfies:
//        every out-neighbour v of u is directly or indirectly connected to t
//        (i.e. there exists a directed path v -> ... -> t).
//   The destination t has no outgoing edge (guaranteed by the statement).
//   Output the minimum length, or -1 if no such path exists.
//   Constraints: 0 < n <= 10000, 0 < m <= 200000, 1 <= u,v,s,t <= n,
//   x != t, s != t.  Time 1000 ms, memory 128 MiB, standard IO, checker = lines.
//
// ---------------------------------------------------------------------------
// Notation
//   canReach(v) : true iff there is a directed path v -> ... -> t
//                 (v == t counts, the empty path).
//   good(u)     : true iff canReach(u) and every out-neighbour v of u has
//                 canReach(v).
//
// Lemma 1.  canReach is computed correctly by a BFS on the reversed graph
//   starting from t.
//   Proof.  In the reversed graph an edge v -> u exists iff u -> v exists, so
//   "v is reached by the reverse BFS from t" is exactly "there is a path
//   v -> ... -> t in G".  BFS explores exactly the reachable set.
//
// Lemma 2.  A path P from s to t satisfies the statement's condition if and
//   only if every vertex of P is good.
//   Proof.
//   (=>) Let u be on P.  u reaches t along P, so canReach(u).  Every
//        out-neighbour v of u reaches t directly (if v is the next vertex of
//        P and v == t), or indirectly via the remainder of P, or, if v is not
//        used by P, the condition itself says v reaches t.  Hence
//        canReach(v) for every out-neighbour, i.e. good(u).
//   (<=) If every u on P is good then for each u all out-neighbours v satisfy
//        canReach(v) by definition, which is exactly the required condition.
//
// Theorem.  The answer equals the BFS distance from s to t inside the induced
//   subgraph on the good vertices, or -1 if s is not good or t is not reached.
//   Proof.  By Lemma 2 a valid path is precisely a path lying in the good
//   subgraph, and conversely every path inside the good subgraph is valid.
//   All edges have length 1, so BFS from s on that subgraph gives the minimum
//   number of edges.  If s is not good no valid path exists at all, because s
//   is the first vertex of every candidate path; output -1.
//
// Algorithm
//   1. read the graph, keep adj[] and radj[] (reverse edges);
//   2. BFS on radj from t  ->  canReach[];
//   3. good[u] = canReach[u] && (all v in adj[u]: canReach[v]);
//   4. if (!good[s]) print -1; else BFS on adj[] restricted to good vertices
//      from s; print dist[t] (or -1 if t was not reached).
//   Complexity O(n + m) time, O(n + m) memory.
//
// Pitfalls checked while solving
//   * It is NOT enough to delete only the vertices that cannot reach t: a
//     vertex that points at such a vertex is also forbidden ("out-edges of
//     every vertex on the path must point to vertices connected to t").
//   * Multi-edges are harmless (they only duplicate adjacency entries).
//     A self-loop u -> u at a good vertex is harmless as well, because
//     canReach(u) is then already required by good(u).
//   * If s == t the empty path is valid iff good[s]; the code prints 0 in
//     that (impossible per constraints) case because dist[s] = 0.
//   * Vertices not reachable from s keep dist = -1; t is printed only after
//     being reached, otherwise -1.
//
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static const int MAXN = 10005;
static const int MAXM = 200005;

static char inBuf[1 << 22];
static int inPos = 0, inLen = 0;

static int readInt() {
    while (inPos < inLen && (inBuf[inPos] < '0' || inBuf[inPos] > '9')) ++inPos;
    int x = 0;
    while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
        x = x * 10 + (inBuf[inPos] - '0');
        ++inPos;
    }
    return x;
}

static int head[MAXN], nxt[MAXM], to[MAXM], ecnt;
static int rhead[MAXN], rnxt[MAXM], rto[MAXM], recnt;

static void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
    rto[recnt] = u; rnxt[recnt] = rhead[v]; rhead[v] = recnt++;
}

static bool canReach[MAXN];
static bool good[MAXN];
static int dist[MAXN];
static int que[MAXN];

int main() {
    inLen = (int)fread(inBuf, 1, sizeof(inBuf), stdin);
    inPos = 0;

    int n = readInt();
    int m = readInt();

    memset(head, 0xff, sizeof(head));
    memset(rhead, 0xff, sizeof(rhead));
    ecnt = recnt = 0;

    for (int i = 0; i < m; ++i) {
        int x = readInt();
        int y = readInt();
        addEdge(x, y);
    }

    int s = readInt();
    int t = readInt();

    // ---- step 1: canReach via BFS on the reversed graph from t -------------
    memset(canReach, 0, sizeof(canReach));
    int qh = 0, qt = 0;
    canReach[t] = true;
    que[qt++] = t;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = rhead[u]; e != -1; e = rnxt[e]) {
            int v = rto[e];
            if (!canReach[v]) {
                canReach[v] = true;
                que[qt++] = v;
            }
        }
    }

    // ---- step 2: good vertices -------------------------------------------
    memset(good, 0, sizeof(good));
    for (int u = 1; u <= n; ++u) {
        if (!canReach[u]) continue;
        bool ok = true;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            if (!canReach[to[e]]) { ok = false; break; }
        }
        good[u] = ok;
    }

    // ---- step 3: BFS on the good subgraph from s --------------------------
    if (!good[s]) {
        printf("-1\n");
        return 0;
    }

    memset(dist, -1, sizeof(dist));
    qh = qt = 0;
    dist[s] = 0;
    que[qt++] = s;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (good[v] && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                que[qt++] = v;
            }
        }
    }

    printf("%d\n", dist[t]);
    return 0;
}
