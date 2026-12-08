// LOJ 2124 "HAOI2015" Tree Painting (on-tree coloring, tree knapsack DP)
// ---------------------------------------------------------------------------
// Problem: a weighted tree with N nodes; pick exactly K nodes to paint black
// (the rest white). Gain = sum of distances over all black-black pairs plus
// sum of distances over all white-white pairs. Maximize the gain.
// Constraints: N <= 2000, 0 <= K <= N, all edge weights positive integers.
//
// Derivation (per-edge contribution + tree knapsack)
//   1) A distance is the sum of edge weights on the path, so the total gain can
//      be split per edge: deleting edge e splits the tree into sides A and B,
//      and e contributes w(e) * (same-color pairs crossing e).
//        black-black crossings   = bA * (K - bA)
//        white-white crossings   = (|A| - bA) * ((N - K) - (|A| - bA))
//      where bA is the number of black nodes on side A.
//      Total gain = sum_e w(e) * ( bA*(K-bA)
//                                  + (|A|-bA)*((N-K)-(|A|-bA)) ).
//   2) Root the tree at 1. Every edge is identified with its child subtree v,
//      so |A| = sz[v]. The contribution of edge (parent(v), v) depends only on
//      how many black nodes live inside subtree v. Hence the standard tree
//      knapsack:
//        dp[u][j] = maximum total contribution of all edges strictly inside
//                   subtree u when exactly j black nodes are placed in it.
//      Merging child v that brings t black nodes:
//        dp[u][j+t] = max( dp[u][j] + dp[v][t]
//                          + w(u,v) * ( t*(K-t)
//                                       + (sz[v]-t)*((N-K)-(sz[v]-t)) ) )
//      Leaf init: dp[u][0] = dp[u][1] = 0.  Answer: dp[1][K].
//   3) Both extreme cases are covered by the same formula, so no special
//      casing is needed: K = 0 keeps only states with j = 0 and the formula
//      degenerates to sum_e w(e)*sz[v]*(N-sz[v]) (the all-pairs distance sum),
//      and K = N degenerates to the same expression with black counts.
//      N = 1 gives dp[1][0] = dp[1][1] = 0, also correct.
//
// Complexity: the knapsack loops are capped by subtree sizes and by K, so the
//   total number of transitions is O(N*K) <= O(N^2) = 4e6.  Time O(N^2),
//   space O(sum_u min(K, sz[u])) <= O(N*K).
// Range: the answer is bounded by maxw * N^3/6.  With maxw <= 2^31-1 and
//   N = 2000 this is about 2.9e18 < 9.2e18, so long long (int64) suffices for
//   every intermediate value as well (all contributions are non-negative).
// ---------------------------------------------------------------------------
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 2005;
static const long long NEG = -1000000000000000000LL;

int N, K;
vector<pair<int, int> > g[MAXN];   // (neighbour, edge weight)
vector<long long> dp[MAXN];        // dp[u][j]: best inner-edge value of subtree u
int sz[MAXN];

void dfs(int u, int fa) {
    sz[u] = 1;
    dp[u].assign(std::min(K, 1) + 1, NEG);
    dp[u][0] = 0;
    if (K >= 1) dp[u][1] = 0;

    for (size_t i = 0; i < g[u].size(); ++i) {
        int v = g[u][i].first;
        int w = g[u][i].second;
        if (v == fa) continue;

        dfs(v, u);

        int limU = std::min(K, sz[u]);
        int limV = std::min(K, sz[v]);
        int nu = std::min(K, sz[u] + sz[v]);
        vector<long long> ndp(nu + 1, NEG);

        for (int j = 0; j <= limU; ++j) {
            if (dp[u][j] == NEG) continue;
            int tmax = std::min(limV, nu - j);
            for (int t = 0; t <= tmax; ++t) {
                if (dp[v][t] == NEG) continue;
                long long whiteInV = (long long)sz[v] - t;             // white nodes in subtree v
                long long whiteOutV = (long long)(N - K) - whiteInV;   // white nodes outside it
                long long cross = (long long)t * (K - t)
                                + whiteInV * whiteOutV;
                long long cand = dp[u][j] + dp[v][t] + (long long)w * cross;
                if (cand > ndp[j + t]) ndp[j + t] = cand;
            }
        }

        dp[u].swap(ndp);
        sz[u] += sz[v];
    }
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    for (int i = 1; i < N; ++i) {
        int fr, to, dis;
        if (scanf("%d %d %d", &fr, &to, &dis) != 3) return 0;
        g[fr].push_back(make_pair(to, dis));
        g[to].push_back(make_pair(fr, dis));
    }

    dfs(1, 0);

    printf("%lld\n", dp[1][K]);
    return 0;
}
