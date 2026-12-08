// LOJ 3040 - "JOISC 2019 Day4" Mergers
//
// Model.
//   Build a multigraph H whose vertices are the K states.  For every
//   highway (tree edge) with endpoints in different states, add one
//   undirected edge between those two states.  (Parallel edges are kept:
//   they matter for bridges.)
//
// Lemma 1.  The country is splittable iff H has a bridge.
//   A split is a partition of the states into two nonempty parts A, B
//   such that the cities of A and the cities of B each induce a
//   connected subtree.  Let X be the cities of A.  In a tree, the
//   induced subgraph on X is a forest with |X| - (#tree edges inside X)
//   components, so X is connected iff
//       (#edges inside X) = |X| - 1.
//   The tree edges are exactly: edges inside single states, plus the
//   edges of H.  Hence, writing cut for the H-edges between A and B,
//       N - 1 = insideA + insideB + cut,
//   and both sides connected is equivalent to
//       (|X|-1) + (|Y|-1) + cut = N - 1,  i.e.  cut = 1.
//   So a split exists iff some cut of H has exactly one edge, which is
//   exactly the definition of a bridge.  (K == 1: no split, H has one
//   vertex and no bridge.)
//
// Lemma 2.  Merging states is contracting vertices of H.  The minimal
//   number of contractions that destroys all bridges equals ceil(L/2),
//   where L is the number of leaves of the bridge tree of H.
//   Contracting two vertices u, v of H contracts the u-v path of the
//   bridge tree into one vertex and turns that path into a cycle; all
//   other bridges stay bridges.  Such a contraction removes at most two
//   leaves, so at least ceil(L/2) contractions are necessary.
//   For the matching bound: if L is even and L >= 4 one can always pick
//   two leaves whose path has at least two branches leaving it (if the
//   tree is a spider with L >= 4 legs any pair works; otherwise two
//   branching vertices give such a pair), so L drops by exactly 2 and
//   induction finishes.  If L is odd, any pair works and the new leaf
//   count is L-1 or L-2; both parities give ceil(L/2) by induction.
//   Hence ceil(L/2) contractions are necessary and sufficient.
//
// Algorithm.
//   1. Build H (<= N-1 edges).
//   2. Find all bridges of H with an iterative Tarjan DFS, handling
//      parallel edges by edge ids.
//   3. Contract every non-bridge edge with DSU; the resulting
//      components are the 2-edge-connected components.
//   4. Degree of a component = number of bridge edges incident to it.
//      L = number of components of degree 1 (L = 0 if only one
//      component).  Answer = (L + 1) / 2.
//
// Complexity: O(N + K) time and memory.

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 500005;
static const int MAXE = 1000005;   // directed entries, 2*(N-1)

int N, K;
int S[MAXN];

int head[MAXN], nxt[MAXE], to[MAXE], idOf[MAXE], ecnt;
int U[MAXN], V[MAXN];              // endpoints per edge id
bool isBridge[MAXN];

int disc[MAXN], low[MAXN], itv[MAXN], par[MAXN], parE[MAXN];
int stk[MAXN];

int dsu[MAXN];

static inline int findRoot(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

static inline void addEdge(int u, int v, int id) {
    to[ecnt] = v;
    idOf[ecnt] = id;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    for (int i = 1; i <= N; i++) head[i] = -1;
    for (int i = 1; i <= K; i++) head[i] = -1;

    vector<int> ea(N - 1), eb(N - 1);
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        ea[i] = a; eb[i] = b;
    }
    for (int i = 1; i <= N; i++) {
        if (scanf("%d", &S[i]) != 1) return 0;
    }

    int E = 0;
    for (int i = 0; i < N - 1; i++) {
        int a = ea[i], b = eb[i];
        if (S[a] != S[b]) {
            int u = S[a], v = S[b];
            U[E] = u; V[E] = v;
            addEdge(u, v, E);
            addEdge(v, u, E);
            E++;
        }
    }

    if (K == 1) {
        printf("0\n");
        return 0;
    }

    // Iterative Tarjan bridge search.
    int timer = 0;
    for (int r = 1; r <= K; r++) {
        if (disc[r]) continue;
        int sp = 0;
        stk[sp++] = r;
        disc[r] = low[r] = ++timer;
        itv[r] = head[r];
        par[r] = 0;
        parE[r] = -1;
        while (sp > 0) {
            int u = stk[sp - 1];
            int e = itv[u];
            if (e != -1) {
                itv[u] = nxt[e];
                int v = to[e];
                int id = idOf[e];
                if (id == parE[u]) continue;
                if (!disc[v]) {
                    par[v] = u;
                    parE[v] = id;
                    disc[v] = low[v] = ++timer;
                    itv[v] = head[v];
                    stk[sp++] = v;
                } else if (disc[v] < low[u]) {
                    low[u] = disc[v];
                }
            } else {
                sp--;
                int p = par[u];
                if (p != 0) {
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] > disc[p]) isBridge[parE[u]] = true;
                }
            }
        }
    }

    // DSU over non-bridge edges -> 2-edge-connected components.
    for (int i = 1; i <= K; i++) dsu[i] = i;
    for (int i = 0; i < E; i++) {
        if (!isBridge[i]) {
            int a = findRoot(U[i]);
            int b = findRoot(V[i]);
            if (a != b) dsu[a] = b;
        }
    }

    // Gather component degrees (only bridge edges matter).
    vector<int> deg(K + 1, 0), rootOf(K + 1, 0);
    for (int i = 1; i <= K; i++) rootOf[i] = findRoot(i);
    for (int i = 0; i < E; i++) {
        if (isBridge[i]) {
            deg[rootOf[U[i]]]++;
            deg[rootOf[V[i]]]++;
        }
    }
    int comps = 0, leaves = 0;
    for (int i = 1; i <= K; i++) {
        if (rootOf[i] == i) {
            comps++;
            if (deg[i] == 1) leaves++;
        }
    }
    if (comps <= 1) {
        printf("0\n");
    } else {
        printf("%d\n", (leaves + 1) / 2);
    }
    return 0;
}
