#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
static int GN, GK, GM;
static vector<pair<int,int>> ineqs;
static bool propagate(vector<ull>& dom) {
    int V = GN * GK;
    while (true) {
        bool changed = false;
        for (auto &pr : ineqs) {
            int r = pr.first, s = pr.second;
            if (dom[r] == 0 || dom[s] == 0) return false;
            int minR = __builtin_ctzll(dom[r]);
            ull lowmask = (minR == 63) ? ~0ULL : ((1ULL << (minR + 1)) - 1);
            ull ns = dom[s] & ~lowmask;
            if (ns == 0) return false;
            if (ns != dom[s]) { dom[s] = ns; changed = true; }
            int maxS = 63 - __builtin_clzll(dom[s]);
            ull keep = (maxS == 0) ? 0ULL : ((1ULL << maxS) - 1);
            ull nr = dom[r] & keep;
            if (nr == 0) return false;
            if (nr != dom[r]) { dom[r] = nr; changed = true; }
        }
        // forced singletons per block
        for (int b = 0; b < GK; b++) {
            int base = b * GN;
            bool inner = true;
            while (inner) {
                inner = false;
                ull forced = 0;
                for (int i = 0; i < GN; i++) {
                    ull d = dom[base + i];
                    if (d == 0) return false;
                    if ((d & (d - 1)) == 0) forced |= d;
                }
                if (forced) {
                    for (int i = 0; i < GN; i++) {
                        ull d = dom[base + i];
                        if ((d & (d - 1)) == 0) continue;
                        ull nd = d & ~forced;
                        if (nd == 0) return false;
                        if (nd != d) { dom[base + i] = nd; changed = true; inner = true; }
                    }
                }
            }
        }
        if (changed) continue;
        // matching feasibility check per block via Kuhn
        for (int b = 0; b < GK; b++) {
            int base = b * GN;
            vector<int> matchVal(GN, -1);
            function<bool(int, vector<char>&)> dfs = [&](int idx, vector<char>& vis) -> bool {
                ull d = dom[base + idx];
                while (d) {
                    int val = __builtin_ctzll(d);
                    d &= d - 1;
                    if (val >= GN || vis[val]) continue;
                    vis[val] = 1;
                    if (matchVal[val] == -1 || dfs(matchVal[val], vis)) {
                        matchVal[val] = idx;
                        return true;
                    }
                }
                return false;
            };
            for (int i = 0; i < GN; i++) {
                vector<char> vis(GN, 0);
                if (!dfs(i, vis)) return false;
            }
        }
        return true;
    }
}
static bool solveCSP(vector<ull>& dom) {
    if (!propagate(dom)) return false;
    int V = GN * GK;
    int bestVar = -1, bestCnt = 1000;
    for (int i = 0; i < V; i++) {
        int pc = __builtin_popcountll(dom[i]);
        if (pc > 1 && pc < bestCnt) { bestCnt = pc; bestVar = i; }
    }
    if (bestVar == -1) {
        // verify all inequalities
        for (auto &pr : ineqs) {
            int r = pr.first, s = pr.second;
            if (!(dom[r] < dom[s])) return false;
        }
        return true;
    }
    vector<ull> bits;
    ull d = dom[bestVar];
    while (d) { ull b = d & (~d + 1); bits.push_back(b); d ^= b; }
    for (ull b : bits) {
        vector<ull> nd = dom;
        nd[bestVar] = b;
        if (solveCSP(nd)) { dom = nd; return true; }
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, m;
    while (cin >> n >> k >> m) {
        if (n == 0) break;
        vector<pair<int,int>> edges(m);
        for (int i = 0; i < m; i++) {
            int r, s; cin >> r >> s;
            --r; --s;
            edges[i] = {r, s};
        }
        if (k == 1) {
            vector<vector<int>> adj(n);
            vector<int> indeg(n, 0);
            for (auto &e : edges) { adj[e.first].push_back(e.second); indeg[e.second]++; }
            priority_queue<int, vector<int>, greater<int>> pq;
            for (int i = 0; i < n; i++) if (indeg[i] == 0) pq.push(i);
            vector<int> order;
            while (!pq.empty()) {
                int u = pq.top(); pq.pop();
                order.push_back(u);
                for (int v : adj[u]) if (--indeg[v] == 0) pq.push(v);
            }
            for (int idx : order) printf("%02d\n", idx + 1);
            printf("\n");
        } else {
            GN = n; GK = k; GM = m;
            ineqs = edges;
            int V = n * k;
            ull allmask = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
            vector<ull> dom(V, allmask);
            solveCSP(dom);
            vector<vector<int>> groups(n);
            for (int a = 0; a < V; a++) {
                int rank = __builtin_ctzll(dom[a]);
                groups[rank].push_back(a + 1);
            }
            for (int r = 0; r < n; r++) {
                sort(groups[r].begin(), groups[r].end());
                for (int i = 0; i < (int)groups[r].size(); i++) {
                    if (i) printf(" ");
                    printf("%02d", groups[r][i]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }
    return 0;
}
