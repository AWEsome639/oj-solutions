#include <bits/stdc++.h>
using namespace std;

/*
 * P3177 [HAOI2015] Tree painting
 *
 * Key idea:
 * For each edge (u, v) with weight w, deleting it splits the tree into the
 * subtree of v (size s) and the remaining part (size n - s). Every pair of
 * nodes whose path uses this edge adds w to the answer exactly once. If the
 * subtree of v contains b black nodes, the number of same-colored pairs
 * crossing the edge is
 *
 *     b * (k - b)  +  (s - b) * ((n - k) - (s - b))
 *
 * (black-black pairs plus white-white pairs). So the total answer is the sum
 * over all edges of w multiplied by that count, and different edges interact
 * only through "how many black nodes their subtree holds".
 *
 * Tree knapsack: dp[u][j] = best total contribution of all edges strictly
 * inside the subtree of u, when that subtree holds exactly j black nodes.
 * Merging a child costs O(min(su, k) * min(sv, k)), which sums to O(n^2).
 */

const long long NEG = -(long long)4e18;

int n, k;
vector<vector<pair<int, int> > > g;
vector<vector<long long> > dp;
vector<int> sz;

void dfs(int u, int p) {
    sz[u] = 1;
    dp[u].assign(2, NEG);
    dp[u][0] = 0;
    if (k >= 1) dp[u][1] = 0;

    for (size_t ei = 0; ei < g[u].size(); ++ei) {
        int v = g[u][ei].first;
        int w = g[u][ei].second;
        if (v == p) continue;

        dfs(v, u);

        int su = sz[u];
        int sv = sz[v];
        int lim = min(su + sv, k);
        if ((int)dp[u].size() < lim + 1) dp[u].resize(lim + 1, NEG);

        /* a goes downward so that every dp[u][a] read here is still the value
           built from previously merged children only */
        for (int a = min(su, k); a >= 0; --a) {
            if (dp[u][a] == NEG) continue;
            long long base = dp[u][a];
            int bmax = min(sv, k - a);
            for (int b = 0; b <= bmax; ++b) {
                if (dp[v][b] == NEG) continue;
                long long cross = (long long)b * (k - b)
                                + (long long)(sv - b) * ((n - k) - (sv - b));
                long long cand = base + dp[v][b] + cross * w;
                if (cand > dp[u][a + b]) dp[u][a + b] = cand;
            }
        }

        sz[u] += sv;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    if (!(cin >> n >> k)) return 0;

    g.assign(n + 1, vector<pair<int, int> >());
    dp.assign(n + 1, vector<long long>());
    sz.assign(n + 1, 0);

    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back(make_pair(v, w));
        g[v].push_back(make_pair(u, w));
    }

    dfs(1, 0);

    cout << dp[1][k] << "\n";
    return 0;
}
