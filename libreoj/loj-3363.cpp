#include <bits/stdc++.h>
using namespace std;

// LOJ 3363 JOI Open 2020 Power Plant
// Pick a connected subtree S of the original tree; every leaf of S must hold a
// generator. Turn on exactly the generator-leaves of S. Then a generator node is
// destroyed iff it is an internal node of S. Profit = #(leaf generators of S)
//              - #(internal generator nodes of S).  Answer = max(0, best S).
//
// dp states (u in S, u joined to parent):
//   A0[u] : u has 0 child-branches  -> u is a leaf  (requires gen[u])          = +1
//   A1[u] : u has 1 child-branch    -> u internal                             + (=gen?-1:0)
//   A2[u] : u has >=2 child-branches-> u internal                             + (=gen?-1:0)
// root states (u is topmost node of S, no parent edge):
//   R0[u] : 0 branches -> deg 0 -> leaf (requires gen[u])
//   R1[u] : 1 branch   -> deg 1 -> leaf (requires gen[u])
//   R2[u] : >=2        -> internal

static const long long NEG = -(1LL << 60);

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int> > g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    vector<char> gen(n + 1, 0);
    {
        vector<char> buf(n + 2);
        scanf("%s", &buf[0]);
        for (int i = 1; i <= n; i++) gen[i] = (buf[i - 1] == '1');
    }

    // iterative dfs order rooted at 1
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    {
        vector<int> st;
        st.push_back(1);
        par[1] = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            order.push_back(u);
            for (size_t i = 0; i < g[u].size(); i++) {
                int v = g[u][i];
                if (v == par[u]) continue;
                par[v] = u;
                st.push_back(v);
            }
        }
    }

    vector<long long> A0(n + 1, NEG), A1(n + 1, NEG), A2(n + 1, NEG);
    long long ans = 0;

    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long rInt = gen[u] ? -1 : 0;
        long long rLeaf = gen[u] ? 1 : 0;

        long long b1 = NEG, b2 = NEG;   // best, 2nd best of best[v]
        long long sumPos = 0;           // sum of positive best[v]
        int cntFeasible = 0, cntPos = 0;
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i];
            if (v == par[u]) continue;
            long long bv = max(A0[v], max(A1[v], A2[v]));
            if (bv <= NEG / 2) continue;
            cntFeasible++;
            if (bv > 0) { sumPos += bv; cntPos++; }
            if (bv > b1) { b2 = b1; b1 = bv; }
            else if (bv > b2) { b2 = bv; }
        }

        // ---- states with parent edge ----
        A0[u] = gen[u] ? 1 : NEG;
        if (cntFeasible >= 1) A1[u] = rInt + b1;
        if (cntFeasible >= 2) {
            long long sel = (cntPos >= 2) ? sumPos : b1 + b2;
            A2[u] = rInt + sel;
        }

        // ---- states where u is the top of S ----
        if (rLeaf > 0) {
            ans = max(ans, rLeaf);                       // R0
            if (cntFeasible >= 1) ans = max(ans, rLeaf + b1);   // R1
        }
        if (cntFeasible >= 2) {
            long long sel = (cntPos >= 2) ? sumPos : b1 + b2;
            ans = max(ans, rInt + sel);                  // R2
        }
    }

    printf("%lld\n", ans);
    return 0;
}
// Time: O(n), Memory: O(n)
