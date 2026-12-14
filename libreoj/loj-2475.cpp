#include <bits/stdc++.h>
// LOJ 2475: cactus, sum of products of all edge-simple trails from 1 to k.
//
// Root the block-cut tree at 1. A child block of v is either a bridge or a
// cycle. D[v] = sum of weights of closed trails based at v inside v's downward
// subtree, including the empty trail (weight 1).
//
// For a child cycle C with total edge product P and members m_i (i=1..t):
//   L_C = 2 * P * prod_i D[m_i]
// is the weight sum of a full loop around C (two orientations; excursions at
// intermediate articulations are folded into D[m_i]).
// Closed trails at v combine loops from a subset of child cycles; the chosen
// loops can be sequenced in |S|! orders, hence:
//   D[v] = sum_{S subset of child cycles} |S|! prod_{C in S} L_C.
//
// Top-down: A[v] = arrival sum at v (before v's own detours), Ans[v]=A[v]D[v].
// Leaving through cycle C excludes C's own loop, so incoming
//   S = A[v] * (closed-trail sum using only sibling cycles of C).
// For member m_j the two arcs contribute their edge product times the product
// of D at intermediate articulations.
using namespace std;

static const long long MOD = 998244353;

struct Edge { int to; long long w; int id; };

int n, m;
vector<vector<Edge>> adj;

struct Cycle {
    int top;
    vector<int> mem;
    long long backW;
    long long L;       // loop weight sum of this cycle
    long long excl;    // sibling-only closed-trail sum at top
};

int main() {
    scanf("%d %d", &n, &m);
    adj.assign(n + 1, {});
    for (int i = 0; i < m; ++i) {
        int x, y; long long w;
        scanf("%d %d %lld", &x, &y, &w);
        adj[x].push_back({y, w, i});
        adj[y].push_back({x, w, i});
    }

    vector<int> par(n + 1, 0), depth(n + 1, 0), parEdge(n + 1, -1);
    vector<long long> pw(n + 1, 1);
    vector<int> vis(n + 1, 0);
    vector<int> post;

    vector<Cycle> cycles;
    vector<vector<int>> childCycles(n + 1);
    vector<int> edgeInCycle(n + 1, 0);

    {
        vector<int> st; vector<int> it(n + 1, 0);
        vis[1] = 1; st.push_back(1);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                Edge e = adj[u][it[u]++];
                int v = e.to;
                if (e.id == parEdge[u]) continue;
                if (!vis[v]) {
                    par[v] = u; pw[v] = e.w; parEdge[v] = e.id;
                    depth[v] = depth[u] + 1;
                    vis[v] = 1; st.push_back(v);
                } else if (vis[v] == 1 && depth[v] < depth[u]) {
                    Cycle c; c.top = v; c.backW = e.w; c.L = 0; c.excl = 0;
                    int cur = u;
                    while (true) {
                        c.mem.push_back(cur);
                        if (cur == v) break;
                        cur = par[cur];
                    }
                    reverse(c.mem.begin(), c.mem.end());
                    int t = (int)c.mem.size() - 1;
                    for (int i = 1; i <= t; ++i) edgeInCycle[c.mem[i]] = 1;
                    childCycles[v].push_back((int)cycles.size());
                    cycles.push_back(c);
                }
            } else {
                vis[u] = 2; post.push_back(u); st.pop_back();
            }
        }
    }

    // factorials up to n
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % MOD;

    vector<long long> D(n + 1, 1);

    // bottom-up: compute L and D
    for (int v : post) {
        int k = (int)childCycles[v].size();
        if (k == 0) { D[v] = 1; continue; }
        vector<long long> L(k);
        for (int i = 0; i < k; ++i) {
            Cycle &c = cycles[childCycles[v][i]];
            int t = (int)c.mem.size() - 1;
            long long P = c.backW;
            long long prodD = 1;
            for (int j = 1; j <= t; ++j) {
                P = P * pw[c.mem[j]] % MOD;
                prodD = prodD * D[c.mem[j]] % MOD;
            }
            c.L = (2 * P % MOD) * prodD % MOD;
            L[i] = c.L;
        }
        // elementary symmetric sums over L
        vector<long long> es(k + 1, 0); es[0] = 1;
        for (int i = 0; i < k; ++i)
            for (int s = i + 1; s >= 1; --s)
                es[s] = (es[s] + es[s - 1] * L[i]) % MOD;
        D[v] = 0;
        for (int s = 0; s <= k; ++s) D[v] = (D[v] + fact[s] * es[s]) % MOD;

        // exclude cycle i: g_s = e_s - L_i * g_{s-1} (elementary sym without i)
        for (int i = 0; i < k; ++i) {
            Cycle &c = cycles[childCycles[v][i]];
            vector<long long> g(k, 0); g[0] = 1;
            for (int s = 1; s < k; ++s)
                g[s] = (es[s] - L[i] * g[s - 1] % MOD + MOD) % MOD;
            c.excl = 0;
            for (int s = 0; s < k; ++s) c.excl = (c.excl + fact[s] * g[s]) % MOD;
        }
    }

    // top-down
    vector<long long> A(n + 1, 0), Ans(n + 1, 0);
    A[1] = 1; Ans[1] = A[1] * D[1] % MOD;

    vector<int> q; q.push_back(1);
    for (int head = 0; head < (int)q.size(); ++head) {
        int v = q[head];

        for (int cid : childCycles[v]) {
            Cycle &c = cycles[cid];
            long long S = A[v] * c.excl % MOD;
            int t = (int)c.mem.size() - 1;
            vector<long long> A1(t + 1, 1), HP(t + 1, 1);
            for (int j = 1; j <= t; ++j) {
                A1[j] = A1[j - 1] * pw[c.mem[j]] % MOD;
                HP[j] = HP[j - 1] * D[c.mem[j]] % MOD;
            }
            vector<long long> A2(t + 2, 1), HS(t + 2, 1);
            for (int j = t; j >= 1; --j) {
                A2[j] = A2[j + 1] * pw[c.mem[j]] % MOD;
                HS[j] = HS[j + 1] * D[c.mem[j]] % MOD;
            }
            for (int j = 1; j <= t; ++j) {
                long long arc1 = A1[j] * HP[j - 1] % MOD;
                long long arc2 = c.backW * A2[j + 1] % MOD * HS[j + 1] % MOD;
                A[c.mem[j]] = S * ((arc1 + arc2) % MOD) % MOD;
                Ans[c.mem[j]] = A[c.mem[j]] * D[c.mem[j]] % MOD;
                q.push_back(c.mem[j]);
            }
        }

        for (Edge e : adj[v]) {
            int u = e.to;
            if (par[u] != v) continue;
            if (edgeInCycle[u]) continue;
            A[u] = Ans[v] * e.w % MOD;
            Ans[u] = A[u] * D[u] % MOD;
            q.push_back(u);
        }
    }

    for (int i = 1; i <= n; ++i) printf("%lld\n", Ans[i]);
    return 0;
}
