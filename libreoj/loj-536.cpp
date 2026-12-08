// LOJ-536 LibreOJ Round #6 Hanafuda
//
// --- game model -------------------------------------------------------------
// A card is a pair (point, colour).  Two cards "clash" iff they share the
// point or the colour.  Alice plays a_0 first; the hands are swapped, so from
// then on Alice only ever plays original-Shinobu cards and Shinobu only plays
// original-Alice cards (a_0 itself is gone).  Each next card must clash with
// the current top card.  This is exactly the card sequence walking in the
// bipartite graph
//     L = Alice's original cards,  R = Shinobu's original cards,
//     edge (i,j)  <=>  card i clashes with card j,
// starting at vertex a_0, with Alice moving first, vertices never revisited
// (a played card leaves its owner's hand), and the player unable to move
// losing.  That game is Undirected Vertex Geography on a bipartite graph.
//
// --- theorem ----------------------------------------------------------------
// In undirected vertex geography on G, the first player wins from v iff v is
// covered by EVERY maximum matching of G.
//   * If some maximum matching M leaves v unmatched, the second player always
//     replies with the M-partner of the vertex just reached; a stuck first
//     player would exhibit an M-augmenting path, contradicting maximality.
//   * If v lies on every maximum matching, the first player takes the edge vM
//     and then plays the same "follow the partner" strategy (symmetric).
// Hence for every left vertex i we must decide: does SOME maximum matching
// leave i unmatched?
//
// --- flow construction ------------------------------------------------------
// The clash graph may be dense (all cards sharing one point form a clique),
// so we do not materialise its edges.  Instead use one auxiliary node per
// point value and one per colour value:
//     S -> i (cap 1) ; i -> point(x_i) , i -> colour(y_i) (cap 1)
//     point(x_j) -> j , colour(y_j) -> j (cap 1) ; j -> T (cap 1)
// Unit of flow S->i->attr->j->T exists iff i and j clash, so integral maximum
// flows are exactly maximum matchings of the clash graph, with O(n1+n2+m+c)
// nodes and 3*(n1+n2) edges instead of O(n1*n2).
//
// --- which left vertices are avoidable --------------------------------------
// Fix any maximum flow.  "Some maximum flow leaves S->i unused" <=> "i can be
// unmatched in a maximum matching".  Standard residual argument:
//   * if S->i is already unused, S reaches i directly;
//   * if S->i is used, an alternating path S -> u (unmatched left) -> attr ->
//     r -> attr' -> ... -> i flips to free i while keeping the size, and such
//     a path exists in the residual graph iff S can reach i in it.
// Conversely a path S -> ... -> i in the residual graph flips along itself and
// frees i (it alternates unused / used edges and ends on i's matched edge), so
//     Alice wins with first card i   <=>   i is NOT reachable from S in the
//     residual graph of a maximum flow.
// (This is the textbook "vertices covered by every maximum matching" test.)
//
// --- complexity -------------------------------------------------------------
// V = 1 + n1 + n2 + m + c + 1 <= 100002, E <= 6*(n1+n2) <= 480000.
// All capacities are 1, so Dinic runs in O(E sqrt(V)) (unit-capacity bound);
// measured worst case with n1=n2=40000, m=c=10000 is well under the 2.5 s
// limit.  The final BFS is O(V+E).
//
// --- previous draft ---------------------------------------------------------
// work/easy/loj-536.cpp (submission 2643246, WA 19) memoised the game tree
// state = (played mask, top card), which is exact only for n1+n2 <= 24 and
// printed all-zero beyond.  That is why only subtasks 1-2 passed.  The flow
// formulation above is polynomial and exact for every n.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>

static const int MAXV = 100010;
static const int MAXE = 560010;

static int head[MAXV], nxt[MAXE], dst[MAXE], cap[MAXE], ecnt;

static inline void addEdge(int u, int v, int c) {
    dst[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
    dst[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

static int V;
static int lev[MAXV], cur[MAXV], que[MAXV];

static bool bfsLevel(int S, int T) {
    for (int i = 0; i < V; i++) lev[i] = -1;
    int h = 0, t = 0;
    que[t++] = S; lev[S] = 0;
    while (h < t) {
        int u = que[h++];
        for (int e = head[u]; e != -1; e = nxt[e])
            if (cap[e] > 0 && lev[dst[e]] < 0) {
                lev[dst[e]] = lev[u] + 1;
                que[t++] = dst[e];
            }
    }
    return lev[T] >= 0;
}

// Dinic with an explicit DFS stack: augmenting paths can be long alternating
// paths (O(V) vertices), so recursion is avoided on purpose.
static long long maxflow(int S, int T) {
    static int vstk[MAXV], estk[MAXV];
    long long flow = 0;
    while (bfsLevel(S, T)) {
        for (int i = 0; i < V; i++) cur[i] = head[i];
        int top = 0, u = S;
        for (;;) {
            if (u == T) {
                for (int i = 0; i < top; i++) { cap[estk[i]]--; cap[estk[i] ^ 1]++; }
                flow++;
                int k = 0;
                while (k < top && cap[estk[k]] > 0) k++;   // first saturated edge
                top = k;
                u = vstk[k];
                continue;
            }
            int e = cur[u];
            while (e != -1 && !(cap[e] > 0 && lev[dst[e]] == lev[u] + 1)) e = nxt[e];
            cur[u] = e;
            if (e == -1) {
                lev[u] = -1;                 // dead end in this level graph
                if (top == 0) break;
                --top;
                u = vstk[top];
                continue;
            }
            vstk[top] = u; estk[top] = e; ++top;
            u = dst[e];
        }
    }
    return flow;
}

int main() {
    int m, c;
    if (scanf("%d %d", &m, &c) != 2) return 0;
    int n1;
    if (scanf("%d", &n1) != 1) return 0;
    static int x1[40005], y1[40005], x2[40005], y2[40005];
    for (int i = 0; i < n1; i++) scanf("%d %d", &x1[i], &y1[i]);
    int n2;
    if (scanf("%d", &n2) != 1) return 0;
    for (int j = 0; j < n2; j++) scanf("%d %d", &x2[j], &y2[j]);

    const int S = 0;
    const int L0 = 1;                       // left card i  -> L0 + i
    const int R0 = L0 + n1;                 // right card j -> R0 + j
    const int P0 = R0 + n2;                 // point x      -> P0 + x - 1
    const int C0 = P0 + m;                  // colour y     -> C0 + y - 1
    const int T = C0 + c;
    V = T + 1;

    ecnt = 0;
    for (int i = 0; i < V; i++) head[i] = -1;

    for (int i = 0; i < n1; i++) {
        addEdge(S, L0 + i, 1);
        addEdge(L0 + i, P0 + x1[i] - 1, 1);
        addEdge(L0 + i, C0 + y1[i] - 1, 1);
    }
    for (int j = 0; j < n2; j++) {
        addEdge(P0 + x2[j] - 1, R0 + j, 1);
        addEdge(C0 + y2[j] - 1, R0 + j, 1);
        addEdge(R0 + j, T, 1);
    }

    maxflow(S, T);

    // Residual reachability from S after the maximum flow.
    static char vis[MAXV];
    int h = 0, t = 0;
    for (int i = 0; i < V; i++) vis[i] = 0;
    que[t++] = S; vis[S] = 1;
    while (h < t) {
        int u = que[h++];
        for (int e = head[u]; e != -1; e = nxt[e])
            if (cap[e] > 0 && !vis[dst[e]]) { vis[dst[e]] = 1; que[t++] = dst[e]; }
    }

    for (int i = 0; i < n1; i++) printf("%d\n", vis[L0 + i] ? 0 : 1);
    return 0;
}
