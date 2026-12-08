// LibreOJ 10088 - Cashier Employment (Asia 2000, ZOJ 1420)
// "yibentong 3.4 example 2": 24-hour supermarket, each hire starts at t_i
// and works 8 consecutive hours; cover R[i] people in hour i with the
// minimum number of hires.
//
// MODEL
// -----
// x[i] = number hired among applicants whose start hour is i,
//        0 <= x[i] <= cnt[i]  (cnt[i] = how many applicants start at i).
// A hire starting at t works hours t, t+1, ..., t+7 (mod 24).  Hence during
// hour i the working hires are exactly those started at i-7, i-6, ..., i
// (mod 24), so the demand constraints are
//     sum_{k=0}^{7} x[(i-k) mod 24] >= R[i].
//
// Let s[0] = 0 and s[j] = x[0] + x[1] + ... + x[j-1] for 1 <= j <= 24.
// Then S = s[24] = total number hired, and every constraint is a difference
// constraint s[v] - s[u] >= w:
//   (C1) x[i] >= 0        =>  s[i+1] - s[i] >= 0
//   (C2) x[i] <= cnt[i]   =>  s[i]   - s[i+1] >= -cnt[i]
//   (C3) i >= 7:          =>  s[i+1] - s[i-7] >= R[i]
//   (C4) i <= 6 (wrap):   =>  s[i+1] - s[17+i] >= R[i] - S
//        because sum_{k=0}^{i} x[k] + sum_{k=17+i}^{23} x[k]
//              = (s[i+1]-s[0]) + (s[24]-s[17+i]) >= R[i].
//   (C5) total is S:         s[24] - s[0] >= S and s[0] - s[24] >= -S.
//
// FEASIBILITY
// -----------
// Build a graph with an edge u -> v of weight w for each s[v]-s[u] >= w.
// The system is feasible iff the graph has no positive-weight cycle:
//   (=>) summing s[v]-s[u] >= w around any cycle gives 0 >= sum(w).
//   (<=) without a positive cycle, longest-path distances from node 0
//        (dist[0]=0, dist others = -INF) are finite, satisfy every edge
//        (dist[v] >= dist[u]+w), and are integral.  Setting s[v]=dist[v]
//        gives integer x[i]=s[i+1]-s[i] with 0 <= x[i] <= cnt[i], total S,
//        and all hourly demands met.
// All 25 nodes are reachable from 0 through the C1 chain, so a 25-pass
// Bellman-Ford that still relaxes on the last pass proves a positive cycle.
//
// MONOTONICITY / BINARY SEARCH
// ----------------------------
// If a set of S hires is feasible and S < N, hire one more applicant: the
// cover only grows, so feasible(S) => feasible(S+1).  Thus the answer is the
// smallest S in [0,N] with feasible(S); check feasible(N) first, otherwise
// print "No Solution".
//
// COMPLEXITY
// ----------
// V = 25, E <= 75 edges.  One feasibility test: O(V*E).  Binary search:
// O(log N) tests.  Total O(T * log N * V * E), tiny for T<=20, N<=1000.
#include <cstdio>
#include <cstring>

static int R[24];
static int cnt[24];

// Difference-constraint graph, at most 75 edges.
static int eu[128], ev[128], ew[128];

static bool feasible(int S) {
    int m = 0;
    for (int i = 0; i < 24; ++i) {
        eu[m] = i;     ev[m] = i + 1; ew[m] = 0;        ++m;  // C1
        eu[m] = i + 1; ev[m] = i;     ew[m] = -cnt[i];  ++m;  // C2
    }
    eu[m] = 0;  ev[m] = 24; ew[m] = S;   ++m;                 // C5
    eu[m] = 24; ev[m] = 0;  ew[m] = -S;  ++m;                 // C5
    for (int i = 0; i < 24; ++i) {
        if (i >= 7) {                                         // C3
            eu[m] = i - 7; ev[m] = i + 1; ew[m] = R[i]; ++m;
        } else {                                              // C4
            eu[m] = 17 + i; ev[m] = i + 1; ew[m] = R[i] - S; ++m;
        }
    }

    const int NEG = -1000000000;
    int dist[25];
    for (int i = 0; i < 25; ++i) dist[i] = NEG;
    dist[0] = 0;

    // Longest paths, 25 nodes => at most 24 useful passes.
    for (int pass = 0; pass < 25; ++pass) {
        bool changed = false;
        for (int e = 0; e < m; ++e) {
            if (dist[eu[e]] == NEG) continue;
            int nd = dist[eu[e]] + ew[e];
            if (nd > dist[ev[e]]) {
                dist[ev[e]] = nd;
                changed = true;
            }
        }
        if (!changed) return true;   // stable: no positive cycle
    }
    return false;                    // still relaxing: positive cycle
}

int main(void) {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        for (int i = 0; i < 24; ++i) scanf("%d", &R[i]);
        int n;
        scanf("%d", &n);
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; ++i) {
            int t;
            scanf("%d", &t);
            ++cnt[t];
        }
        if (!feasible(n)) {
            puts("No Solution");
            continue;
        }
        int lo = 0, hi = n;          // feasible(hi) is true
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (feasible(mid)) hi = mid;
            else lo = mid + 1;
        }
        printf("%d\n", lo);
    }
    return 0;
}
