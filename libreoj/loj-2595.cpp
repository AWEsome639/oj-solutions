// LibreOJ #2595 "Water Diversion into the City" (NOIP2010) -- AC solution
// displayId 2595, API id 2595 (no displayId/API-id drift), 1000 ms, 128 MiB.
// checker = lines (case sensitive); 2 official samples; no file IO.
// Statistics at selection time (queryProblemSet, 2026-12-07): SUB 1087 / AC 325.
//
// INPUT
//   N rows, M columns of heights.  A plant may be built only in row 1.
//   Water may move from a cell to an edge-adjacent cell of STRICTLY smaller
//   height.  A city is served iff some row-1 plant reaches it.
//   Every city in row N must be served.
// OUTPUT
//   line 1: 1 if possible, else 0;
//   line 2: minimum number of plants if possible, else the number of row-N
//           cities that cannot be served.
//
// ALGORITHM
//   1) Sort all cells by height ascending.  Since water only moves to a
//      strictly lower cell, when a cell u is processed every strictly lower
//      neighbour is already processed.
//      Let [lo(u), hi(u)] be the interval of row-N columns reachable from u.
//      Recurrence over lower neighbours v:
//          lo(u) = min lo(v),   hi(u) = max hi(v),
//      and if u itself lies in row N, also include u's own column.
//      A cell that reaches no row-N cell keeps lo = M+1, hi = 0.
//   2) Feasibility: one multi-source DFS from every row-1 cell, moving only
//      downwards, marks all cells reachable from at least one plant.  Count
//      marked row-N cells; if fewer than M, print 0 and that count.
//      Do NOT derive this count from the intervals: in an infeasible
//      instance the reachable column set of a source need not be an interval,
//      so min/max would over-count the covered columns.
//   3) Feasible case: for every row-1 cell use its interval [lo,hi] and solve
//      the minimum interval cover of [1..M] greedily.  Start covered = 0;
//      repeatedly, among intervals with lo <= covered+1, extend to the
//      largest hi.  This is optimal for covering a line by intervals.
//
// CORRECTNESS SKETCH (why the interval of step 1 is exact)
//   Assume every row-N city is reachable, otherwise step 2 has already
//   returned.  Claim: the set S(u) of row-N columns reachable from any cell u
//   is a contiguous interval.  Suppose a,c in S(u) with a<b<c and b not in
//   S(u).  Take descending paths P_a, P_c from u to (N,a) and (N,c).  Together
//   with the bottom segment a..c they bound a region; if P_a and P_c meet
//   before the bottom, restart at their last common cell (the region only
//   shrinks).  Since b is reachable from row 1, some descending path Q from
//   row 1 ends at (N,b).  Q cannot cross the bottom segment except at its
//   endpoint, hence it first touches P_a or P_c at a cell w (or starts at u).
//   Then u -> w along the path and w -> ... -> (N,b) form a descending walk,
//   so b is in S(u), a contradiction.  Therefore S(u) is an interval and the
//   min/max recurrence computes it exactly, by induction on height.
//   Once the intervals are exact, the standard exchange argument proves the
//   greedy: the first chosen interval must start at column 1, and among those
//   taking the one with the largest right end never hurts; repeat.
//
// COMPLEXITY
//   O(N*M*log(N*M)) time (sorting; all other passes are linear),
//   O(N*M) memory.  N,M <= 500 => 250000 cells, well inside the limits.
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    const int W = m + 2;                 // padded row width
    const int SZ = (n + 2) * W;
    vector<int> h(SZ, 0);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%d", &h[i * W + j]);

    // ---- step 1: intervals reachable downwards, processed by height ----
    const int NCELL = n * m;
    vector<int> ord(NCELL);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            ord[(i - 1) * m + (j - 1)] = i * W + j;
    sort(ord.begin(), ord.end(), [&h](int a, int b) { return h[a] < h[b]; });

    vector<int> lo(SZ, m + 1), hi(SZ, 0);
    static const int dx[4] = {-1, 1, 0, 0};
    static const int dy[4] = {0, 0, -1, 1};
    for (int t = 0; t < NCELL; ++t) {
        int u = ord[t];
        int i = u / W, j = u % W;
        int a = m + 1, b = 0;
        if (i == n) { a = j; b = j; }            // this city is in the last row
        for (int d = 0; d < 4; ++d) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
            int v = ni * W + nj;
            if (h[v] >= h[u]) continue;          // water goes strictly down
            if (lo[v] <= m) {
                if (lo[v] < a) a = lo[v];
                if (hi[v] > b) b = hi[v];
            }
        }
        lo[u] = a;
        hi[u] = b;
    }

    // ---- step 2: multi-source reachability from the first row ----
    vector<char> vis(SZ, 0);
    vector<int> stk;
    stk.reserve(NCELL);
    for (int j = 1; j <= m; ++j) {
        int u = W + j;                            // (1, j)
        vis[u] = 1;
        stk.push_back(u);
    }
    int reached = 0;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        int i = u / W, j = u % W;
        if (i == n) ++reached;
        for (int d = 0; d < 4; ++d) {
            int ni = i + dx[d], nj = j + dy[d];
            if (ni < 1 || ni > n || nj < 1 || nj > m) continue;
            int v = ni * W + nj;
            if (vis[v]) continue;
            if (h[v] >= h[u]) continue;
            vis[v] = 1;
            stk.push_back(v);
        }
    }
    if (reached < m) {
        printf("0\n%d\n", m - reached);
        return 0;
    }

    // ---- step 3: minimum interval cover of columns 1..m ----
    vector<pair<int, int> > seg;
    seg.reserve(m);
    for (int j = 1; j <= m; ++j) {
        int u = W + j;
        if (lo[u] <= m) seg.push_back(make_pair(lo[u], hi[u]));
    }
    sort(seg.begin(), seg.end());
    int covered = 0, used = 0;
    size_t idx = 0;
    while (covered < m) {
        int best = covered;
        while (idx < seg.size() && seg[idx].first <= covered + 1) {
            if (seg[idx].second > best) best = seg[idx].second;
            ++idx;
        }
        if (best <= covered) break;   // impossible once all row-N cells are reachable
        covered = best;
        ++used;
    }
    printf("1\n%d\n", used);
    return 0;
}
