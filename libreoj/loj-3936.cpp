#include <bits/stdc++.h>
using namespace std;

// LOJ 3936 「USACO 2023.1 Platinum」Subtree Activation
// Reduce to: min-weight circuit (Eulerian multigraph, connected) on the graph
//   tree edge p-c  : weight sub[p]-sub[c]
//   edge S-v       : weight sub[v]
// Answer = dp(root)[connected-to-S][even parity] with the subtree DP below
// (official solution by Benjamin Qi).
// Iterative post-order so that a 2*10^5 deep chain cannot blow the stack.

static const long long BIG = (long long)1e18;

int N;
vector<int> par_;
vector<vector<pair<int, int> > > adj;
vector<long long> X;
vector<array<array<long long, 2>, 2> > dp;

static inline void ckmin(long long &a, long long b) { if (b < a) a = b; }

int main() {
    if (scanf("%d", &N) != 1) return 0;
    vector<int> p(N, -1);
    for (int i = 1; i < N; i++) {
        scanf("%d", &p[i]);
        p[i]--;
    }
    vector<int> sub(N, 1);
    for (int i = N - 1; i >= 1; i--) sub[p[i]] += sub[i];

    adj.assign(N, vector<pair<int, int> >());
    for (int i = 1; i < N; i++) {
        int w = sub[p[i]] - sub[i];
        adj[i].push_back(make_pair(p[i], w));
        adj[p[i]].push_back(make_pair(i, w));
    }
    X.assign(N, 0);
    for (int i = 0; i < N; i++) X[i] = sub[i];

    // build order without recursion
    vector<int> order;
    order.reserve(N);
    {
        vector<int> st;
        st.push_back(0);
        vector<int> par(N, -2);
        par[0] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                if (v == par[u]) continue;
                par[v] = u;
                st.push_back(v);
            }
        }
        par_ = par;
    }

    dp.assign(N, array<array<long long, 2>, 2>());
    for (int idx = N - 1; idx >= 0; idx--) {
        int u = order[idx];
        array<array<long long, 2>, 2> ret;
        // NOTE: (0,0) must be zero-initialised, everything else BIG
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++) ret[i][j] = BIG;
        ret[0][0] = 0;              // no edge at all
        ret[0][1] = BIG;            // unreachable
        ret[1][1] = X[u];           // edge S-u used once
        ret[1][0] = 2 * X[u];       // edge S-u used twice

        for (size_t ei = 0; ei < adj[u].size(); ei++) {
            int y = adj[u][ei].first, w = adj[u][ei].second;
            if (y == par_[u]) continue;
            array<array<long long, 2>, 2> nret;
            for (int i = 0; i < 2; i++)
                for (int j = 0; j < 2; j++) nret[i][j] = BIG;
            const array<array<long long, 2>, 2> &cret = dp[y];
            for (int a = 0; a < 2; a++)
                for (int b = 0; b < 2; b++) {
                    if (ret[a][b] >= BIG) continue;
                    for (int c = 0; c < 2; c++)
                        for (int d = 0; d < 2; d++) {
                            if (cret[c][d] >= BIG) continue;
                            if (d) {   // use edge u-y once
                                ckmin(nret[a | c][b ^ d], ret[a][b] + cret[c][d] + w);
                            } else {
                                if (c) // don't use edge u-y
                                    ckmin(nret[a][b ^ d], ret[a][b] + cret[c][d]);
                                ckmin(nret[a | c][b ^ d], ret[a][b] + cret[c][d] + 2LL * w);
                            }
                        }
                }
            ret = nret;
        }
        dp[u] = ret;
    }

    printf("%lld\n", dp[0][1][0]);
    return 0;
}
// Time: O(N), Memory: O(N)
