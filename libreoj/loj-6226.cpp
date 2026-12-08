// LibreOJ #6226 "Knights Coexistence" (Network Flow 24 Problems)
// displayId 6226, API id 6226 (no displayId/API-id drift), 1000 ms, 256 MiB.
// checker: lines (case sensitive).  No subtasks; single 100-point test group.
// Statistics at selection time (queryProblemSet, 2026-12-07): SUB 1450 / AC 601.
//
// PROBLEM
//   An n x n chessboard (1 <= n <= 200) has m blocked cells.  Place as many
//   knights as possible so that no two attack each other.  A knight attacks the
//   eight cells at (+-1,+-2) or (+-2,+-1).  Print the maximum number of knights.
//
// MODEL
//   Build the "attack graph" G: one vertex per free cell, an undirected edge
//   between two free cells iff a knight on one attacks the other.  The answer
//   is the maximum independent set of G, i.e. |V(G)| - tau(G) where tau is the
//   minimum vertex cover size.
//
// KEY FACT (bipartite)
//   A knight move changes x+y by +-3 or +-1, always an odd number, hence it
//   flips the parity of x+y.  So G is bipartite with parts
//       L = free cells with (x+y) even,   R = free cells with (x+y) odd.
//   (Every edge has one endpoint in each part.)
//
// KEY FACT (Konig)
//   In a bipartite graph, maximum matching = minimum vertex cover (Konig's
//   theorem; the standard proof: a maximum matching M gives a cover by taking
//   alternating reachability from unmatched left vertices; no edge is
//   uncovered, and |cover| = |M|; conversely a cover of size c leaves an
//   independent set of size |V|-c, so max independent <= |V| - |M| by weak
//   duality, and the cover above attains it).  Therefore
//       max independent set = |V(G)| - max matching.
//   It remains to compute a maximum matching of a bipartite graph, which
//   Hopcroft-Karp does in O(E * sqrt(V)).
//
// ALGORITHM (Hopcroft-Karp)
//   - Left vertices are free cells with even x+y; right vertices odd x+y.
//   - adj[u] lists right neighbours of left u (only left -> right edges are
//     stored, so every undirected edge is stored exactly once).
//   - BFS: dist[u] = length (in matching edges) of the shortest alternating
//     path from an unmatched left vertex to u; also records whether some
//     augmenting path ending in a free right vertex exists.
//   - DFS: from an unmatched left u, follow unmatched edges u->v; if v is free
//     we augment; otherwise continue to w = matchR[v] only when
//     dist[w] == dist[u] + 1.  dist strictly grows along the recursion, so the
//     recursion terminates; failed left vertices get dist = -1 (pruned).
//   - Repeat BFS+DFS phases until BFS finds no augmenting path.  Standard
//     Hopcroft-Karp bound: O(sqrt(V)) phases, each phase O(E).
//
// COMPLEXITY
//   V = number of free cells <= 40000, E <= 8 * V / 2 <= 160000 (each free
//   cell has at most 8 knight moves, every edge is counted from its left end
//   only).  Time O(E * sqrt(V)) <= about 6.4e7 operations, memory O(V + E).
//   This is comfortably inside 1000 ms / 256 MiB at n = 200.
//
// IMPLEMENTATION NOTES
//   - Cells are numbered id = x*n + y (0-based).
//   - freeCount is counted from the blocked[] array, not from n*n-m, so
//     duplicate obstacle lines (not expected by the statement) cannot corrupt
//     the vertex count.
//   - Arrays are global/static (40000 ints each), no deep stack use beyond the
//     HK DFS recursion depth (at most the number of left vertices, well inside
//     the default stack).
//
// SELF-CHECK (done offline, not in the submitted source)
//   - official sample: "3 2 / 1 1 / 3 3" -> 5
//   - brute-force maximum independent set over all vertex subsets for n <= 4
//     agrees on thousands of random boards
//   - ASan+UBSan clean at n = 200, m = 0 and random m
//
#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200;
static const int MAXV = MAXN * MAXN;

static int n, m;
static bool blocked[MAXV];
static int matchL[MAXV];          // left u -> right v, -1 if unmatched
static int matchR[MAXV];          // right v -> left u, -1 if unmatched
static int distv[MAXV];           // BFS layer of a left vertex
static vector<int> adj[MAXV];     // left -> right edges only

static const int DX[8] = {1, 1, -1, -1, 2, 2, -2, -2};
static const int DY[8] = {2, -2, 2, -2, 1, -1, 1, -1};

// Returns true iff at least one augmenting path exists (i.e. some free right
// vertex is reachable).  Fills distv[] for left vertices.
static bool bfs() {
    queue<int> q;
    for (int x = 0; x < n; ++x) {
        for (int y = 0; y < n; ++y) {
            int u = x * n + y;
            if (blocked[u] || ((x + y) & 1)) continue;
            if (matchL[u] == -1) { distv[u] = 0; q.push(u); }
            else distv[u] = -1;
        }
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            int w = matchR[v];
            if (w == -1) {
                found = true;
            } else if (distv[w] == -1) {
                distv[w] = distv[u] + 1;
                q.push(w);
            }
        }
    }
    return found;
}

// Tries to find one augmenting path starting at left vertex u.
static bool dfs(int u) {
    for (size_t k = 0; k < adj[u].size(); ++k) {
        int v = adj[u][k];
        int w = matchR[v];
        if (w == -1 || (distv[w] == distv[u] + 1 && dfs(w))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    distv[u] = -1;
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        --x; --y;
        blocked[x * n + y] = true;
    }

    int freeCount = 0;
    for (int u = 0; u < n * n; ++u) {
        matchL[u] = -1;
        matchR[u] = -1;
        if (!blocked[u]) ++freeCount;
    }

    for (int x = 0; x < n; ++x) {
        for (int y = 0; y < n; ++y) {
            int u = x * n + y;
            if (blocked[u] || ((x + y) & 1)) continue;
            for (int d = 0; d < 8; ++d) {
                int nx = x + DX[d];
                int ny = y + DY[d];
                if (nx < 0 || nx >= n || ny < 0 || ny >= n) continue;
                int v = nx * n + ny;
                if (!blocked[v]) adj[u].push_back(v);
            }
        }
    }

    int matching = 0;
    while (bfs()) {
        for (int u = 0; u < n * n; ++u) {
            if (blocked[u] || ((u / n + u % n) & 1)) continue;
            if (matchL[u] == -1 && dfs(u)) ++matching;
        }
    }

    printf("%d\n", freeCount - matching);
    return 0;
}
