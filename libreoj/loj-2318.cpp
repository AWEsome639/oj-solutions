// LOJ 2318 "NOIP2017" Treasure.  displayId = API id = 2318.
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   There are n houses and m weighted undirected roads.  The sponsor digs one
//   free tunnel from the surface to a house of our choice; that house has
//   depth 1.  Then we dig roads.  Digging a road from an already dug house p
//   to an undug house q costs
//        w(p, q) * (number of houses on the dug path from the root to p,
//                   counting both the root and p)  =  w(p, q) * depth(p).
//   Roads that are already dug are free to walk on.  We must end up with all
//   n houses dug; minimise the total digging cost.
//   Limits: 1 <= n <= 12, 0 <= m <= 1000, 1 <= v <= 500000.
//   Time 1000 ms, memory 256 MiB.
//
// ---------------------------------------------------------------------------
// Model.
//   Any optimal plan is a spanning tree T of the graph, rooted at the chosen
//   root r (the free tunnel).  Digging exactly the tree edges in BFS order is
//   always feasible, and a non-tree edge is never useful: it neither helps to
//   reach a new house cheaper (the multiplier depends only on depth, so we may
//   simply pick the cheapest parent), nor does it reduce any multiplier.  So
//      OPT = min over roots r and spanning trees T of
//            sum_{v != r} depth_T(v) * w(v, parent_T(v)),   depth_T(r) = 1.
//
// DP.
//   f[mask][d] = minimum cost of a layered construction that has already dug
//   exactly the houses of mask (the root is in mask), every dug house has
//   depth <= d, and the next layer would be charged the multiplier d.
//   Start:  f[1 << r][1] = 0 for every r.
//   For every mask, every non-empty T subset of complement(mask) and every d:
//      W(T, mask) = sum_{v in T} min_{u in mask} w(u, v)
//      f[mask | T][d + 1] = min(f[mask | T][d + 1],
//                               f[mask][d] + d * W(T, mask)).
//   (W is infinite when some v in T has no road to mask; such a transition is
//   skipped.  All quantities fit in 32-bit int: at most 11 edges, each at most
//   500000 * 12 = 6e6, so the answer is below 6.6e7.)
//   Answer: min over d of f[full][d].
//
// Proof that the DP value equals OPT.
//   (DP <= OPT)  Fix any rooted tree T with root r and let S_k be the set of
//   houses of depth <= k (S_1 = {r}).  The DP may follow the layer sequence
//   S_1, S_2, ...  When it adds T_k = S_{k+1} \ S_k at multiplier k, every
//   v in T_k has its tree parent in S_k, hence
//        min_{u in S_k} w(u, v) <= w(v, parent_T(v)),
//   so the DP path costs at most
//        sum_k k * sum_{v in T_k} w(v, parent_T(v)) = cost(T).
//   Taking the best over all trees, DP value <= OPT.
//   (OPT <= DP)  Conversely take a layer sequence attaining the DP value.  For
//   every v added in the layer T_k, choose as its parent an argmin u in the
//   previously dug set S_{k-1}.  Every parent lies in an earlier layer, so the
//   chosen edges contain no cycle and form a spanning tree rooted at the start
//   house.  The real depth of that parent is at most k-1, hence the real cost
//   of the edge is depth(parent) * w <= k * min = the amount charged by the DP;
//   summing over all vertices, the cost of this tree is at most the DP value.
//   Hence OPT <= DP value.
//   Both inequalities give equality.  []
//
// Complexity.
//   There are sum_mask 2^(n-|mask|) = 3^n pairs (mask, T); with the d loop and
//   an O(popcount(T)) evaluation of W the worst-case work is O(n^2 * 3^n),
//   about 7.6e7 elementary operations for n = 12 at the very worst, and much
//   less in practice because every pair is visited once per reachable depth.
//   Memory: O(n * 2^n) for the min-edge table plus O(2^n * n) for f, i.e. well
//   under 1 MiB with 32-bit ints (the TLE submissions used ~260 MB).
//
// Edge cases / no silent clamping.
//   * n = 1: the free tunnel already reaches the only house, answer 0.
//   * Parallel roads: only the cheapest road between a pair can ever be used.
//   * Self loops cannot help and are ignored.
//   * A disconnected graph is impossible for a valid test (the houses could
//     not all be dug).  Should such contradictory input appear, f[full][*]
//     stays INF and the program prints 0: a defined fallback, not UB and not a
//     silently clamped valid answer.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstring>

static const int INF = 0x3f3f3f3f;

int main() {
    int n, m;
    if (scanf("%d%d", &n, &m) != 2) return 0;

    static int w[12][12];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) w[i][j] = INF;

    for (int e = 0; e < m; ++e) {
        int a, b, v;
        if (scanf("%d%d%d", &a, &b, &v) != 3) break;
        --a;
        --b;
        if (a == b) continue;              // self loop: never useful
        if (v < w[a][b]) w[a][b] = w[b][a] = v;   // keep the cheapest road
    }

    if (n == 1) {
        printf("0\n");
        return 0;
    }

    const int full = (1 << n) - 1;

    // mn[v][mask] = min over u in mask of w[v][u]  (INF if no such road).
    static int mn[12][1 << 12];
    for (int v = 0; v < n; ++v) {
        mn[v][0] = INF;
        for (int mask = 1; mask <= full; ++mask) {
            int bit = mask & (-mask);
            int u = __builtin_ctz(mask);
            int rest = mn[v][mask ^ bit];
            mn[v][mask] = rest < w[v][u] ? rest : w[v][u];
        }
    }

    static int f[1 << 12][13];
    memset(f, 0x3f, sizeof(f));
    for (int r = 0; r < n; ++r) f[1 << r][1] = 0;

    for (int d = 1; d < n; ++d) {
        for (int mask = 0; mask <= full; ++mask) {
            int cur = f[mask][d];
            if (cur >= INF) continue;
            int comp = full ^ mask;
            for (int sub = comp; sub; sub = (sub - 1) & comp) {
                int sum = 0;
                for (int t = sub; t; t &= t - 1) {
                    int v = __builtin_ctz(t);
                    int c = mn[v][mask];
                    if (c >= INF) {
                        sum = INF;
                        break;
                    }
                    sum += c;
                }
                if (sum >= INF) continue;
                int val = cur + d * sum;
                if (val < f[mask | sub][d + 1]) f[mask | sub][d + 1] = val;
            }
        }
    }

    int ans = INF;
    for (int d = 1; d <= n; ++d)
        if (f[full][d] < ans) ans = f[full][d];

    // Disconnected contradictory input: no spanning tree exists; print 0.
    if (ans >= INF) ans = 0;
    printf("%d\n", ans);
    return 0;
}
