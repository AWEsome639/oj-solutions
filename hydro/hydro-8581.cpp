// Hydro 8581 -- luogu#P4554 "Xiao Ming's Game" (Zhongshan 2009)
//
// Statement (multi test case).
//   Board of n rows and m columns, every cell is '#' or '@'.
//   A move goes to one of the 4 orthogonal neighbours.  If the cell we move
//   ONTO has the same type as the cell we stand ON, the move costs 0,
//   otherwise it costs 1.  For every test case print the minimum total cost
//   from (x1,y1) to (x2,y2).  Input ends with the line "0 0".
//   Coordinates are 0-based, x = row, y = column (rows are read top to
//   bottom).  1 <= n,m <= 500.
//
// Model.
//   Build an undirected graph: one vertex per cell id = x*m + y, one edge
//   between every pair of orthogonal neighbours, weight
//       w(u,v) = (type[u] != type[v])  in {0,1}.
//   The move cost only depends on the two cells, so the weight is symmetric
//   and "cost of entering v" equals "cost of leaving u along uv".
//   The answer is the shortest path length from src to dst.
//   A grid has no parallel edges and no self loops, so no deduplication is
//   needed (each neighbour pair appears once).
//
// Algorithm: 0-1 BFS.
//   Dijkstra is correct but a heap is unnecessary because every weight is
//   either 0 or 1.  Keep a double-ended queue of vertices whose distance has
//   just been decreased.  When u is popped, relaxing an edge of weight 0
//   pushes v to the FRONT, an edge of weight 1 pushes v to the BACK.  Then
//   the deque is always sorted by nondecreasing distance (the front holds a
//   vertex with the smallest current tentative distance), which is exactly
//   the Dijkstra settling order; hence the first time a vertex is popped its
//   distance is final and each edge is relaxed O(1) times.
//   No visited array is required: a vertex may sit in the deque several
//   times, and popping an entry always uses its current (already decreased)
//   dist value, which can only cause harmless re-relaxation.
//
// Multi test case handling.
//   Read (n,m); stop at "0 0" or at EOF.  Every case owns a freshly
//   initialised dist array, so state cannot leak between cases, and exactly
//   one line is printed per case.
//
// Complexity: O(n*m) time and O(n*m) memory per case, fully iterative.
//   Maximum answer is n*m-1 <= 249999, so 32-bit int is sufficient.
//
// ASCII only, C++14, scanf/printf, standard streams only, no recursion.

#include <bits/stdc++.h>
using namespace std;

static char rowbuf[512];

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2) {
        if (n == 0 && m == 0) break;      // documented terminator
        if (n <= 0 || m <= 0) break;      // defensive; real data has n,m >= 1

        const int tot = n * m;

        // Row-major cell types: id = x*m + y.
        vector<unsigned char> cell(tot);
        for (int i = 0; i < n; ++i) {
            scanf("%s", rowbuf);
            for (int j = 0; j < m; ++j)
                cell[i * m + j] = (unsigned char)rowbuf[j];
        }

        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        const int src = x1 * m + y1;
        const int dst = x2 * m + y2;

        const int INF = 0x3f3f3f3f;
        vector<int> dist(tot, INF);
        deque<int> dq;

        dist[src] = 0;
        dq.push_back(src);

        while (!dq.empty()) {
            int u = dq.front();
            dq.pop_front();
            int du = dist[u];             // current best, may be < entry key
            int ux = u / m;
            int uy = u - ux * m;

            // Up.
            if (ux > 0) {
                int v = u - m;
                int w = (cell[v] != cell[u]) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w) dq.push_back(v); else dq.push_front(v);
                }
            }
            // Down.
            if (ux + 1 < n) {
                int v = u + m;
                int w = (cell[v] != cell[u]) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w) dq.push_back(v); else dq.push_front(v);
                }
            }
            // Left.
            if (uy > 0) {
                int v = u - 1;
                int w = (cell[v] != cell[u]) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w) dq.push_back(v); else dq.push_front(v);
                }
            }
            // Right.
            if (uy + 1 < m) {
                int v = u + 1;
                int w = (cell[v] != cell[u]) ? 1 : 0;
                if (du + w < dist[v]) {
                    dist[v] = du + w;
                    if (w) dq.push_back(v); else dq.push_front(v);
                }
            }
        }

        printf("%d\n", dist[dst]);
    }
    return 0;
}
