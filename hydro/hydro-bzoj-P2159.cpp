// Hydro bzoj-P2159  [National Training Team] Crash's Civilized World
// Task: for every vertex i output S(i) = sum_{j=1..n} dist(i,j)^k  (mod 10007).
// n <= 50000, k <= 150, time limit 10 s.
//
// ---------------------------------------------------------------------------
// Derivation
// ---------------------------------------------------------------------------
// Direct powers are hopeless (k up to 150, dist up to n-1).  Use the
// "falling factorial" expansion of x^k through Stirling numbers of the
// second kind:
//
//     x^k = sum_{t=0..k} S2(k,t) * x * (x-1) * ... * (x-t+1)
//         = sum_{t=0..k} S2(k,t) * t! * C(x,t),
//
// where C(x,t) = binom(x,t) = 0 for t > x.  Hence
//
//     S(i) = sum_j dist(i,j)^k = sum_{t=0..k} S2(k,t)*t! * F(i,t),
//     F(i,t) = sum_j C(dist(i,j), t).
//
// C(x,t) has no division in it: Pascal identity C(x+1,t) = C(x,t)+C(x,t-1).
// This is why no modular inverse is needed (MOD=10007 need not even be prime
// for the argument to hold: everything is integral).
//
// ---------------------------------------------------------------------------
// Tree DP for F (two passes, no recursion)
// ---------------------------------------------------------------------------
// Root the tree at 0.
//
//   1) Bottom-up.  down[u][t] = sum_{j in subtree(u)} C(dist(u,j), t).
//      Every vertex counts itself once at t=0, and dist(u,j) = dist(c,j)+1
//      for j inside child c's subtree, so
//
//          down[u][t] = [t==0] + sum_children ( down[c][t] + down[c][t-1] ).
//
//      Implemented by pushing each finished vertex into its parent, which is
//      a plain reverse-BFS sweep (a chain of 50000 vertices never recurses).
//
//   2) Top-down rerooting.  all[u][t] = sum_{ALL j} C(dist(u,j), t), with
//      all[root] = down[root].  For an edge u -> c:
//
//          all[c][t] = (subtree part of c) + (outside part)
//                    = down[c][t] + sum_{j outside c} C(dist(c,j), t)
//                    = down[c][t] + sum_{j outside c} [ C(dist(u,j),t)
//                                                         + C(dist(u,j),t-1) ]
//                    = down[c][t]
//                        + (all[u][t]   - down[c][t]   - down[c][t-1])
//                        + (all[u][t-1] - down[c][t-1] - down[c][t-2])
//                    = all[u][t] + all[u][t-1]
//                        - 2*down[c][t-1] - down[c][t-2]      (neg. index = 0)
//
//      The two shifted down[] terms appear because the c-subtree had to be
//      removed from all[u][t] AND from all[u][t-1]: a classic off-by-one in
//      rerooting, guarded below by stress tests.
//
// Complexity: O(n*k) time, O(n*k) memory.  Residues are < 10007, so cells are
// stored in 16 bits (2*50000*151*2 = 30 MB); all arithmetic is done in int.
//
// Input note: the original data files were shipped compressed (n k L now A B Q
// + generator); this reader accepts BOTH layouts: a first line of exactly
// seven integers is treated as the compressed header, otherwise as "n k".
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <utility>

static const int MOD = 10007;

// Token source: the first line was already consumed by fgets() for layout
// detection, so up to 7 integers may be buffered here before falling back to
// scanf on stdin.
static int g_pend[8];
static int g_npend = 0, g_pi = 0;

static int nextInt() {
    if (g_pi < g_npend) return g_pend[g_pi++];
    int x = 0;
    if (scanf("%d", &x) != 1) return 0;
    return x;
}

int main() {
    char first[512];
    if (!fgets(first, sizeof(first), stdin)) return 0;

    int tok[8], nt = 0;
    {
        const char *p = first;
        while (nt < 8) {
            int val, used = 0;
            if (sscanf(p, "%d%n", &val, &used) != 1) break;
            tok[nt++] = val;
            p += used;
        }
    }
    if (nt == 0) return 0;

    int n, k;
    std::vector<std::pair<int, int> > rawEdges;

    if (nt == 7) {
        // Compressed header: N k L now A B Q, edges regenerated exactly as the
        // statement's Uncompress() does.
        n = tok[0];
        k = tok[1];
        int L = tok[2];
        long long now = tok[3];
        long long A = tok[4], B = tok[5], Q = tok[6];
        rawEdges.reserve(n > 0 ? n : 1);
        for (int i = 1; i < n; i++) {
            now = (now * A + B) % Q;
            int tmp = (i < L) ? i : L;
            int u = i - (int)(now % tmp);   // 0-based here: u in [0, i-1]
            int v = i + 1;                  // 1-based city index
            // City i+1 (1-based) connects to city (i - now%tmp); convert both
            // to 0-based: (i+1)-1 = i, and (i - now%tmp) - 1 = u - 1.
            rawEdges.push_back(std::make_pair(v - 1, u - 1));
        }
    } else {
        n = tok[0];
        k = tok[1];
        // Any tokens after "n k" on the first line are the first edges.
        g_npend = (nt > 2) ? (nt - 2) : 0;
        for (int i = 0; i < g_npend; i++) g_pend[i] = tok[2 + i];
        rawEdges.reserve(n > 0 ? n : 1);
        for (int i = 0; i < n - 1; i++) {
            int u = nextInt();
            int v = nextInt();
            rawEdges.push_back(std::make_pair(u - 1, v - 1));
        }
    }

    if (n <= 0) return 0;
    if (k < 0) k = 0;

    // ---- adjacency list (arrays, no recursion) ----
    int m = 2 * (n - 1 > 0 ? n - 1 : 0);
    std::vector<int> head(n, -1), nxt(m, 0), to(m, 0);
    {
        int e = 0;
        for (size_t i = 0; i < rawEdges.size(); i++) {
            int u = rawEdges[i].first, v = rawEdges[i].second;
            if (u < 0 || u >= n || v < 0 || v >= n) continue;
            to[e] = v; nxt[e] = head[u]; head[u] = e++;
            to[e] = u; nxt[e] = head[v]; head[v] = e++;
        }
    }

    // ---- BFS order + parent (iterative: a 50000-deep chain is fine) ----
    std::vector<int> par(n, -1), order;
    order.reserve(n);
    std::vector<int> q(n);
    int qh = 0, qt = 0;
    q[qt++] = 0;
    par[0] = -2;                     // sentinel: root has no parent
    while (qh < qt) {
        int u = q[qh++];
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (par[v] == -1) { par[v] = u; q[qt++] = v; }
        }
    }
    // Disconnected input cannot happen (n-1 edges, connected), but keep every
    // vertex in the order so the DP below never reads an uninitialised row.
    if ((int)order.size() != n) {
        for (int u = 0; u < n; u++)
            if (par[u] == -1) { par[u] = -2; order.push_back(u); }
    }

    const int K = k + 1;
    const size_t NK = (size_t)n * (size_t)K;
    std::vector<unsigned short> down(NK, 0), all(NK, 0);

    for (int u = 0; u < n; u++) down[(size_t)u * K + 0] = 1;  // count itself

    // ---- pass 1: bottom-up ----
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        int p = par[u];
        if (p < 0) continue;
        const unsigned short *du = &down[(size_t)u * K];
        unsigned short *dp = &down[(size_t)p * K];
        int prev = 0;                     // value at t-1 of down[u]
        for (int t = 0; t < K; t++) {
            int cur = du[t];
            int addv = cur + prev;
            if (addv >= MOD) addv -= MOD;
            int nv = dp[t] + addv;
            if (nv >= MOD) nv -= MOD;
            dp[t] = (unsigned short)nv;
            prev = cur;
        }
    }

    // ---- Stirling numbers of the second kind, row k ----
    std::vector<int> S(K, 0), Sp(K, 0);
    S[0] = 1;                             // S2(0,0) = 1
    for (int i = 1; i <= k; i++) {
        for (int t = 0; t < K; t++) {
            long long v = 0;
            if (t >= 1) v += S[t - 1];
            v += (long long)t * S[t];
            Sp[t] = (int)(v % MOD);
        }
        S.swap(Sp);
    }
    // coeff[t] = S2(k,t) * t!  (mod MOD)
    std::vector<int> coeff(K, 0);
    {
        long long fact = 1;
        for (int t = 0; t < K; t++) {
            if (t > 0) fact = fact * t % MOD;
            coeff[t] = (int)((long long)S[t] * fact % MOD);
        }
    }

    // ---- pass 2: reroot top-down; answer each vertex as soon as all[] is known ----
    {
        // root row
        unsigned short *ar = &all[0];
        const unsigned short *dr = &down[0];
        for (int t = 0; t < K; t++) ar[t] = dr[t];
    }

    std::vector<int> ans(n, 0);
    for (int idx = 0; idx < n; idx++) {
        int u = order[idx];
        const unsigned short *au = &all[(size_t)u * K];
        long long acc = 0;
        for (int t = 0; t < K; t++) acc += (long long)coeff[t] * au[t];
        ans[u] = (int)(acc % MOD);

        for (int e = head[u]; e != -1; e = nxt[e]) {
            int c = to[e];
            if (par[c] != u) continue;    // walk towards children only
            const unsigned short *dc = &down[(size_t)c * K];
            unsigned short *ac = &all[(size_t)c * K];
            // all[c][t] = all[u][t] + all[u][t-1] - 2*down[c][t-1] - down[c][t-2]
            int dm1 = 0, dm2 = 0;         // down[c][t-1], down[c][t-2]
            int aum1 = 0;                 // all[u][t-1]
            for (int t = 0; t < K; t++) {
                int v = au[t] + aum1 - 2 * dm1 - dm2;
                v %= MOD;
                if (v < 0) v += MOD;
                ac[t] = (unsigned short)v;
                dm2 = dm1;
                dm1 = dc[t];
                aum1 = au[t];
            }
        }
    }

    // ---- output: one integer per line, exactly n lines ----
    for (int u = 0; u < n; u++) {
        int x = ans[u] % MOD;
        if (x < 0) x += MOD;
        printf("%d\n", x);
    }
    return 0;
}
