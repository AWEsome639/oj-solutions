// LOJ #6121  "Network Flow 24 Problems"  Island Rescue / Gu Dao Ying Jiu
//
// Statement (condensed, translated from zh_CN):
//   An n x m grid maze.  Between two side-adjacent cells there may be nothing
//   (open), a wall (g = 0), or a locked door of class g (1 <= g <= p).  A door
//   of class g is passable iff the walker currently holds a key of class g.
//   Some cells contain keys: a key of class q opens every door of class q.
//   Start at cell (1,1) (north-west), rescue the soldier at (n,m) (south-east).
//   Every move to a side-adjacent cell costs 1; picking up keys and opening
//   doors cost 0.  Keys are kept forever.  Print the minimum number of moves,
//   or -1 when (n,m) is unreachable.
//   Constraints: n, m, p <= 10, k < 150, 1 <= q_i <= p, 0 <= g_i <= p.
//   (k = number of listed walls/doors, s = number of keys; a listed pair is
//   undirected, and an adjacent pair that is NOT listed is open ground.)
//
// ---------------------------------------------------------------------------
// Solution: BFS over the state (cell, key mask).  Time O(n m 2^p),
//           memory O(n m 2^p); with the limits the state count is <= 102400.
// ---------------------------------------------------------------------------
//
// Why (cell, mask) is a sufficient state.
//   The maze is static; the only thing that changes the set of legal moves is
//   which key classes the walker holds.  Holding a key never expires and no
//   door consumes a key, so the walker's future depends only on the current
//   cell and on the set of held key classes -- not on the order in which the
//   keys were collected, nor on how many copies of a key were picked up.
//   Hence a state is a pair (u, mask), where bit (q-1) of mask means "a key of
//   class q is held".  There are at most n*m <= 100 cells and 2^p <= 1024
//   masks, i.e. at most 102400 states.
//
// Transitions from (u, mask) to a side-adjacent cell v:
//   * edge type g = -1 (pair not listed)  -> always allowed;
//   * edge type g = 0  (wall)             -> never allowed;
//   * edge type g >= 1 (door of class g)  -> allowed iff bit (g-1) is set.
//   Entering v costs 1 and gives mask | keys[v]: keys are taken instantly and
//   free, so the OR is exact and independent of the visiting order.  Holding
//   extra keys never hurts, so no "use up a key" bookkeeping is needed.
//
// Correctness.
//   L1 (every rescue walk -> a state path).  Take any legal walk from (1,1) to
//      (n,m).  Record at every moment the current cell and the set of keys
//      collected so far.  Initially the mask is keys[(1,1)] (the start cell's
//      keys are picked up for free before the first move).  A move is legal
//      exactly when the transition rule above allows it: a wall is never
//      crossed, a door's class bit is held at that moment, and the mask after
//      the move is the old mask OR keys[v].  So the recorded sequence is a path
//      of the same length in the state graph.
//   L2 (every state path -> a rescue walk).  Conversely, follow a path of the
//      state graph and perform the corresponding moves.  By construction the
//      current mask equals keys[start] OR the keys of all cells visited (each
//      step ORs keys[v]), so every door crossed really is opened by a key that
//      was collected earlier, and no wall is crossed.  Thus it is a legal walk
//      of the same length.
//   L3 (BFS optimality).  L1/L2 give a length-preserving bijection between
//      legal walks and state-graph paths.  All transitions have weight 1, so
//      plain BFS from the initial state discovers states in nondecreasing
//      distance; the first popped state whose cell is (n,m) has the minimum
//      possible number of moves, and L2 shows that value is attainable.
//   L4 (unreachable).  If the BFS queue empties without popping a state at
//      (n,m), no state-graph path reaches (n,m); by L1 no legal walk does, so
//      -1 is correct.
//   L5 (start = target).  For n = m = 1 the initial state is already at the
//      target; because the target test happens when a state is popped, the
//      answer 0 needs no special case.
//
// Edge cases handled, not clamped:
//   * start cell contains keys -> initial mask includes keys[0];
//   * several keys on one cell / repeated key classes -> OR accumulates them;
//   * a door listed in either direction -> the edge table stores both ways;
//   * p = 0 (no classes) -> mask space has size 1 and the code still works;
//   * -1 is a genuine answer and is printed as is (no silent clamp to 0).
//
// Complexity: at most 4 transitions per state, so at most 409600 relaxed
//   transitions; dist uses 1024 * 100 ints (about 400 KiB), the edge table
//   100 * 100 ints (about 40 KiB).  Every distance fits in int.
//
// Implementation notes:
//   * input coordinates are 1-based, internal cell ids are 0-based;
//   * state encoding: code = mask * cells + cell (code < 102400, int is fine);
//   * all shifts are by p (<= 10) or g-1 (<= 9), never >= 32, so no UB;
//   * no floating point, no modular arithmetic, no inverse, no division of
//     anything except code by a positive constant; no recursion.
//
// The tags of this task say "network flow", but the intended model above is a
// shortest path on an expanded state graph; a flow formulation is unnecessary.

#include <cstdio>
#include <queue>

namespace {
const int MAX_P = 10;                 // p <= 10
const int MAX_CELLS = 100;            // n*m <= 10*10
const int MAX_MASKS = 1 << MAX_P;     // 1024
}  // namespace

int edge[MAX_CELLS][MAX_CELLS];       // -1 open, 0 wall, g >= 1 door class g
int keys[MAX_CELLS];                  // key-class bitmask stored in a cell
int dist[MAX_MASKS][MAX_CELLS];       // -1 = unvisited

int main() {
    int n = 0, m = 0, p = 0;
    if (std::scanf("%d %d %d", &n, &m, &p) != 3) return 0;
    const int cells = n * m;
    const int masks = 1 << p;

    for (int i = 0; i < cells; ++i) {
        keys[i] = 0;
        for (int j = 0; j < cells; ++j) edge[i][j] = -1;
    }
    for (int mk = 0; mk < masks; ++mk)
        for (int i = 0; i < cells; ++i) dist[mk][i] = -1;

    int k = 0;
    std::scanf("%d", &k);
    for (int t = 0; t < k; ++t) {
        int x1, y1, x2, y2, g;
        std::scanf("%d %d %d %d %d", &x1, &y1, &x2, &y2, &g);
        const int u = (x1 - 1) * m + (y1 - 1);
        const int v = (x2 - 1) * m + (y2 - 1);
        edge[u][v] = g;
        edge[v][u] = g;               // the relation is symmetric
    }

    int s = 0;
    std::scanf("%d", &s);
    for (int t = 0; t < s; ++t) {
        int x, y, q;
        std::scanf("%d %d %d", &x, &y, &q);
        keys[(x - 1) * m + (y - 1)] |= 1 << (q - 1);
    }

    const int target = cells - 1;
    const int start_mask = keys[0];   // keys on the entrance are free to take
    dist[start_mask][0] = 0;
    std::queue<int> bfs;
    bfs.push(start_mask * cells + 0);

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    while (!bfs.empty()) {
        const int code = bfs.front();
        bfs.pop();
        const int mask = code / cells;
        const int u = code % cells;
        const int d = dist[mask][u];
        if (u == target) {
            std::printf("%d\n", d);
            return 0;
        }
        const int x = u / m;
        const int y = u % m;
        for (int dir = 0; dir < 4; ++dir) {
            const int nx = x + dx[dir];
            const int ny = y + dy[dir];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            const int v = nx * m + ny;
            const int g = edge[u][v];
            if (g == 0) continue;                                   // wall
            if (g > 0 && ((mask >> (g - 1)) & 1) == 0) continue;    // locked
            const int nm = mask | keys[v];
            if (dist[nm][v] != -1) continue;
            dist[nm][v] = d + 1;
            bfs.push(nm * cells + v);
        }
    }

    std::puts("-1");
    return 0;
}
