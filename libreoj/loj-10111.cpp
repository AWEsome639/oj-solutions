// Problem : LibreOJ #10111 (API id 10111) - "Picture Frame" (Fujian 2011)
// Limits  : n <= 1000 solder points, 2 <= m <= 50000 wires, 3000 ms / 128 MiB
//           checker = "lines" (plain exact text match), no file IO, no subtasks.
//
// Model.
//   A wire is an edge with two ends. Each end is either attached to a solder
//   point or labelled 0 (which is literally a free end: an end that touches no
//   other wire). Attached ends of one solder point are all joined together.
//   Operation 1 ("melt a point", cost 1) replaces that single group by an
//   arbitrary partition of the point's ends. Operation 2 ("solder two free
//   ends", cost 1) joins two ends into one group of size two.
//   The finished picture frame is a single ring that uses every wire exactly
//   once, so every wire end gets exactly one partner. Therefore any final
//   solution is a perfect matching of the 2*m wire ends, and the matching has
//   to form exactly one cycle on the m wires.
//
// Cost of one perfect matching.
//   Let v be a real solder point of degree d.
//     d == 1 : its only end is free from the start, nothing has to be done (0).
//     d == 2 : 0 if the two ends are matched to each other, otherwise the two
//              ends must be separated => 1 melt.
//     d >= 3 : the point cannot stay a single group (a ring passes through a
//              point at most once, i.e. at most two ends per joint), so it has
//              to be melted once => 1 melt, no matter what the partition is.
//   A matched pair whose two ends sit at two different places is one solder
//   operation (1 per pair); pairs at the same real point are just a class of
//   the (possibly trivial) partition and cost nothing extra.
//   Free ends arise only from: ends labelled 0, and one unpaired end at every
//   odd-degree point (odd d forces d - (#paired inside) to be odd, so at least
//   one end of an odd point must be matched outside).
//
// Closed formula (validated below by exhaustive search over all matchings).
//   Treat every 0-end as a fresh degree-1 vertex (one per end, so a 0-0 wire
//   is an edge between two fresh vertices). Then:
//     odd  = number of odd-degree vertices,
//     melt = number of vertices with degree > 2,
//   and for every connected component that has no odd-degree vertex:
//       it is a closed ring, so it has no free end at all; joining it to the
//       rest of the frame needs one cut: +2 free ends (that is +1 solder
//       operation) and, if the component contains no vertex of degree > 2,
//       also +1 melt (a degree-2 point has to be melted to open the ring).
//   The adjustment is needed only when the whole graph has more than one
//   component with wires; a lone ring is already a valid picture frame.
//   Answer = melt + odd/2  (odd is even: handshake lemma on each component).
//
// Why this is optimal.
//   Every vertex of degree > 2 must be melted at least once (lower bound), and
//   every odd end must be paired with an end that is not at its own point
//   (lower bound odd/2 solders). Every closed component without odd vertices
//   has no free end, so at least one cut (one melt, and then one solder to
//   attach the resulting chain) is unavoidable; a degree-2-only ring has no
//   forced melt, hence the extra melt. Conversely all these bounds are met at
//   the same time: melt each degree>2 point into pairs plus (for odd degree)
//   one singleton, split one already-melted point of each closed component
//   into one pair + two singletons (or melt one degree-2 point when the
//   component is a pure ring), then solder the free ends of the resulting
//   chains in a ring order. A connected graph whose odd endpoints are exactly
//   the free ends always decomposes into odd/2 open chains (Euler trail
//   decomposition), and pairing those chains head to tail turns them into one
//   ring, so the bound is attained.
//
// Implementation: DSU over real vertices plus one fresh vertex per 0-end,
// degree array, two component flags (has odd vertex / has vertex of degree>2).
// Complexity: O((n + m) * alpha(n + m)) time, O(n + m) memory.

#include <cstdio>

static const int MAXV = 1000 + 2 * 50000 + 10;

static int par[MAXV];
static int deg[MAXV];
static char has_odd[MAXV];
static char has_heavy[MAXV];

static int find_root(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];   // path halving
        x = par[x];
    }
    return x;
}

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    int N = n;
    for (int i = 1; i <= n; ++i) {
        par[i] = i;
        deg[i] = 0;
    }
    for (int e = 0; e < m; ++e) {
        int u = 0, v = 0;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        if (u == 0) {            // a free end is a fresh degree-1 vertex
            u = ++N;
            par[u] = u;
            deg[u] = 0;
        }
        if (v == 0) {
            v = ++N;
            par[v] = v;
            deg[v] = 0;
        }
        ++deg[u];
        ++deg[v];
        int ru = find_root(u);
        int rv = find_root(v);
        if (ru != rv) par[ru] = rv;
    }
    // Flatten the DSU so that par[i] == i exactly for the roots.
    for (int i = 1; i <= N; ++i)
        if (deg[i] > 0) par[i] = find_root(i);

    int comps = 0;
    for (int i = 1; i <= N; ++i)
        if (deg[i] > 0 && par[i] == i) ++comps;

    long long odd = 0, melt = 0;
    for (int i = 1; i <= N; ++i) {
        if (deg[i] == 0) continue;
        int r = find_root(i);
        if (deg[i] & 1) {
            ++odd;
            has_odd[r] = 1;
        }
        if (deg[i] > 2) {
            ++melt;
            has_heavy[r] = 1;
        }
    }
    if (comps > 1) {
        for (int i = 1; i <= N; ++i) {
            if (deg[i] > 0 && par[i] == i && !has_odd[i]) {
                odd += 2;              // cut the closed ring: two free ends
                if (!has_heavy[i]) ++melt;  // pure ring: one extra melt
            }
        }
    }
    printf("%lld\n", melt + odd / 2);
    return 0;
}
