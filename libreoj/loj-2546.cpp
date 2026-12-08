// LibreOJ #2546 "JSOI2018" Sneak Operation
// Count total dominating sets of size k in a tree, modulo 1e9+7.
//
// A set S is feasible iff every vertex has at least one neighbour in S.
// DP over the rooted tree. For vertex u define
//   a = 1 if u is selected, else 0
//   b = 1 if u already has a selected CHILD (so u is dominated from below)
// All vertices of the subtree except possibly u itself are fully dominated
// inside the subtree (a selected vertex also needs a selected neighbour).
//
// Merge child v into u:
//   - if a(u)=1 then v is dominated by u, whatever the state of v is;
//   - if a(u)=0 then v must already be dominated inside its own subtree,
//     i.e. the child state must have b(v)=1;
//   - u becomes dominated from below iff v is selected (b(u) |= a(v)).
// At the root require b=1 (no parent can dominate it).
//
// Complexity: classic tree knapsack merge with subtree-size caps, O(n*k).

#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;
static const int MOD = 1000000007;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;

    vector<vector<int> > adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (k <= 0 || k > n) {
        printf("0\n");
        return 0;
    }

    // Root the tree at 1, build a BFS order (parent before child).
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    par[1] = -1;
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (size_t e = 0; e < adj[u].size(); ++e) {
            int v = adj[u][e];
            if (v == par[u]) continue;
            par[v] = u;
            order.push_back(v);
        }
    }

    // dp[u] holds 4 * (cap + 1) ints, cap = min(subtree_size(u), k).
    // State (a,b) at offset ((a*2+b) * (cap+1) + j) with j selected vertices.
    vector<vector<int> > dp(n + 1);

    for (int oi = n - 1; oi >= 0; --oi) {
        int u = order[oi];

        // Start with the single vertex u: (a=0,b=0) and (a=1,b=0).
        int cap = 1;  // a single vertex already has size 1
        if (cap > k) cap = k;
        vector<int> cur(4 * (cap + 1), 0);
        int cc0 = cap + 1;
        cur[0] = 1;              // (a=0,b=0,j=0)
        cur[2 * cc0 + 1] = 1;    // (a=1,b=0,j=1): u itself is selected

        for (size_t e = 0; e < adj[u].size(); ++e) {
            int v = adj[u][e];
            if (par[v] != u) continue;  // only children
            vector<int> &g = dp[v];
            int capv = (int)g.size() / 4 - 1;
            int cg = capv + 1;
            int ncap = min(cap + capv, k);
            int nc = ncap + 1;

            // Summaries of the child states.
            // S0/S1: child not selected / selected, child domination ignored
            //        (valid when u is selected and dominates v).
            // T0/T1: same but child must be dominated from below (u not selected).
            vector<int> S0(cg), S1(cg), T0(cg), T1(cg);
            for (int t = 0; t <= capv; ++t) {
                int g00 = g[t];
                int g01 = g[cg + t];
                int g10 = g[2 * cg + t];
                int g11 = g[3 * cg + t];
                S0[t] = g00 + g01;
                if (S0[t] >= MOD) S0[t] -= MOD;
                S1[t] = g10 + g11;
                if (S1[t] >= MOD) S1[t] -= MOD;
                T0[t] = g01;
                T1[t] = g11;
            }

            vector<int> ndp(4 * nc, 0);
            int cc = cap + 1;
            for (int j = 0; j <= cap; ++j) {
                int x00 = cur[j];
                int x01 = cur[cc + j];
                int x10 = cur[2 * cc + j];
                int x11 = cur[3 * cc + j];
                if ((x00 | x01 | x10 | x11) == 0) continue;

                int tmax = min(capv, k - j);
                for (int t = 0; t <= tmax; ++t) {
                    int p = j + t;
                    ll n00 = (ll)x00 * T0[t];
                    ll n01 = (ll)x01 * (T0[t] + T1[t]) + (ll)x00 * T1[t];
                    ll n10 = (ll)x10 * S0[t];
                    ll n11 = (ll)x11 * (S0[t] + S1[t]) + (ll)x10 * S1[t];

                    int *dst = &ndp[0];
                    dst[p] = (int)((dst[p] + n00) % MOD);
                    dst[nc + p] = (int)((dst[nc + p] + n01) % MOD);
                    dst[2 * nc + p] = (int)((dst[2 * nc + p] + n10) % MOD);
                    dst[3 * nc + p] = (int)((dst[3 * nc + p] + n11) % MOD);
                }
            }

            cur.swap(ndp);
            cap = ncap;
            vector<int>().swap(g);  // free child memory
        }

        dp[u].swap(cur);
    }

    int rcap = (int)dp[1].size() / 4 - 1;
    if (k > rcap) {
        printf("0\n");
        return 0;
    }
    int rcc = rcap + 1;
    ll ans = (ll)dp[1][rcc + k] + dp[1][3 * rcc + k];  // (0,1) + (1,1)
    printf("%d\n", (int)(ans % MOD));
    return 0;
}
