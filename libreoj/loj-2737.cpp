// LOJ 2737 - "JOISC 2016 Day 3 - Telegram" (Denpo)
// Task: N vertices, every vertex i has exactly one outgoing edge i -> A[i]
// (A[i] != i).  Changing the target of vertex i costs C[i].  Find the minimum
// total cost so that the whole graph becomes strongly connected.
//
// ---------------------------------------------------------------------------
// KEY OBSERVATION
// ---------------------------------------------------------------------------
// Every vertex keeps out-degree exactly 1 after the changes.  A directed graph
// with out-degree 1 on every vertex is strongly connected iff it is one single
// directed cycle through all N vertices: strong connectivity makes every vertex
// reachable, and walking forward from any vertex must eventually visit all N of
// them (out-degree 1 means the walk is unique) before it closes.  Hence the
// final target assignment is a permutation with exactly one cycle.
//
// Conversely any such permutation is reachable: a vertex pays C[i] exactly when
// its target differs from the original A[i].
//
// So we want: a permutation P with one cycle, minimizing
//     sum of C[i] over all i with P[i] != A[i].
// Equivalently: keep ("select") a maximum-cost subset of the original edges
// subject to the kept edges being extendable to a single cycle.  A vertex's
// original edge is either kept (target kept, cost 0) or changed (cost C[i]).
//
// ---------------------------------------------------------------------------
// STRUCTURE OF THE ORIGINAL GRAPH
// ---------------------------------------------------------------------------
// Out-degree 1 for everybody, so every connected component is one directed
// cycle with trees hanging on it (edges of the trees point towards the cycle).
// The only directed cycles of the original graph are these component cycles.
//
// A set of kept original edges is extendable to one cycle iff
//   (a) every vertex has at most 1 kept incoming edge, and
//   (b) the kept edges contain no directed cycle, unless the kept edges are
//       already the single cycle through every vertex.
// Reason: the final cycle has in-degree 1 and out-degree 1 everywhere, and the
// kept edges are a subset of it.  So the kept edges must be vertex-disjoint
// directed paths.  Such paths can always be joined into one cycle by changing
// the target of the tail of each path to the head of the next path (targets are
// arbitrary and every changed edge is paid for).  The exception is a closed
// kept cycle: it cannot be joined without breaking it.
//
// Because each vertex owns exactly one candidate edge, condition (a) becomes:
// for every target vertex t, choose at most one in-edge u -> t of the original
// graph.  The choices for different targets are independent, except that a
// component cycle may become closed (condition (b)).
//
// ---------------------------------------------------------------------------
// LOWER BOUND
// ---------------------------------------------------------------------------
// For a fixed target t let best(t) = maximum C[u] among original edges u -> t
// (best(t) = 0 when t has no original in-edge).  At most one edge into t can be
// kept, so the total cost is at least
//     sumAll - sum_t best(t).
// Equality is possible iff no component cycle is entirely kept.
//
// A component cycle C cannot be entirely kept.  For every cycle edge v -> t the
// extra cost of NOT keeping it (compared with the per-target optimum) is
//     loss(v -> t) = max(0, C[v] - second(t)),
// where second(t) is the largest C[u] over in-edges u -> t with u != v.
// (If some other in-edge of t is at least as expensive, best(t) already does
// not use v -> t, so this cycle is broken for free.)
// The cycle needs at least one lost edge, and each cycle is independent of all
// others, so the lower bound is
//     sumAll - sum_t best(t) + sum_over_cycles min_{v->t in cycle} loss(v->t).
//
// ---------------------------------------------------------------------------
// MATCHING UPPER BOUND (CONSTRUCTION)
// ---------------------------------------------------------------------------
// Start from the per-target maximum.  For every component cycle that is still
// completely kept, swap its cheapest cycle edge for the second best in-edge of
// the same target (or remove it if no other in-edge exists).  This costs
// exactly the bound and leaves vertex-disjoint paths (every kept cycle broken).
// At least one kept edge is dropped in every component, so at least one path
// tail exists; paths of different components can be chained in any order, and
// if only one path remains it can be closed because (as shown below) its tail's
// old target is not its head unless the original graph was already one cycle.
// Each tail's new target (head of the next path) is a different vertex, so the
// paid changes are real changes.  Therefore the bound is attained.
//
// The one case needing no change at all: the original graph already is a
// single cycle through all N vertices.  Then the answer is 0 (and the formula
// above would wrongly charge one break).
//
// ---------------------------------------------------------------------------
// COMPLEXITY
// ---------------------------------------------------------------------------
// O(N) time, O(N) memory.  Subtask 1 (N <= 10), 2 (N <= 15), 3 (N <= 3000)
// and 4 (N <= 100000, C[i] <= 1e9) are all covered; the total cost can reach
// 1e14 so all sums use 64-bit integers.

#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> to(n + 1);
    vector<long long> cost(n + 1);
    for (int i = 1; i <= n; ++i) {
        long long c;
        if (scanf("%d %lld", &to[i], &c) != 2) return 0;
        cost[i] = c;
    }

    // top1[t] / top2[t]: largest and second largest C[u] among edges u -> t.
    // Duplicates are handled: a second edge with the same cost also fills top2.
    vector<long long> top1(n + 1, 0), top2(n + 1, 0);
    long long sumAll = 0;
    for (int v = 1; v <= n; ++v) {
        sumAll += cost[v];
        int h = to[v];
        if (cost[v] > top1[h]) {
            top2[h] = top1[h];
            top1[h] = cost[v];
        } else if (cost[v] > top2[h]) {
            top2[h] = cost[v];
        }
    }
    long long sumBest = 0;
    for (int t = 1; t <= n; ++t) sumBest += top1[t];

    // Find every directed cycle of the functional graph (state: 0 unseen,
    // 1 on the current walk, 2 finished) and add the cheapest break per cycle.
    vector<int> state(n + 1, 0);
    vector<int> path;
    long long extra = 0;
    bool wholeSingleCycle = false;

    for (int s = 1; s <= n; ++s) {
        if (state[s] != 0) continue;
        path.clear();
        int u = s;
        while (state[u] == 0) {
            state[u] = 1;
            path.push_back(u);
            u = to[u];
        }
        if (state[u] == 1) {
            // u lies on the current walk: walk around the cycle once.
            long long bestLoss = -1;
            int len = 0;
            int cur = u;
            do {
                int t = to[cur];
                long long other = (cost[cur] == top1[t]) ? top2[t] : top1[t];
                long long loss = cost[cur] - other;
                if (loss < 0) loss = 0;
                if (bestLoss < 0 || loss < bestLoss) bestLoss = loss;
                ++len;
                cur = t;
            } while (cur != u);
            if (len == n) wholeSingleCycle = true;
            extra += bestLoss;
        }
        for (size_t i = 0; i < path.size(); ++i) state[path[i]] = 2;
    }

    if (wholeSingleCycle) {
        // Already strongly connected, no change needed.
        printf("0\n");
        return 0;
    }
    printf("%lld\n", sumAll - sumBest + extra);
    return 0;
}
