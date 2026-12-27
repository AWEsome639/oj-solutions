#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, X;
    if (scanf("%d %d %d", &N, &M, &X) != 3) return 0;
    vector<vector<int>> g(N + 1), rg(N + 1);
    for (int i = 0; i < M; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        rg[b].push_back(a);
    }
    // iterative Kosaraju first pass
    vector<char> vis(N + 1, 0);
    vector<int> it(N + 1, 0), order;
    order.reserve(N);
    vector<int> st;
    st.reserve(N);
    for (int s = 1; s <= N; ++s) {
        if (vis[s]) continue;
        vis[s] = 1;
        st.push_back(s);
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (!vis[v]) { vis[v] = 1; st.push_back(v); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    // second pass on reversed graph
    vector<int> comp(N + 1, -1), compSize;
    for (int idx = N - 1; idx >= 0; --idx) {
        int s = order[idx];
        if (comp[s] != -1) continue;
        int cid = (int)compSize.size();
        int csz = 0;
        st.clear();
        st.push_back(s);
        comp[s] = cid;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            csz++;
            for (int v : rg[u]) {
                if (comp[v] == -1) { comp[v] = cid; st.push_back(v); }
            }
        }
        compSize.push_back(csz);
    }
    int C = (int)compSize.size();
    // dedup condensation edges
    vector<pair<int,int>> edges;
    edges.reserve(M);
    for (int u = 1; u <= N; ++u) {
        for (int v : g[u]) {
            int cu = comp[u], cv = comp[v];
            if (cu != cv) edges.push_back({cu, cv});
        }
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    vector<int> deg(C, 0);
    vector<vector<int>> dag(C);
    for (auto &e : edges) {
        dag[e.first].push_back(e.second);
        deg[e.second]++;
    }
    vector<int> topo;
    topo.reserve(C);
    vector<int> q;
    for (int i = 0; i < C; ++i) if (deg[i] == 0) q.push_back(i);
    for (size_t qi = 0; qi < q.size(); ++qi) {
        int u = q[qi];
        topo.push_back(u);
        for (int v : dag[u]) if (--deg[v] == 0) q.push_back(v);
    }
    vector<int> best(C, 0), ways(C, 0);
    for (int i = 0; i < C; ++i) { best[i] = compSize[i]; ways[i] = 1 % X; }
    for (int u : topo) {
        for (int v : dag[u]) {
            int cand = best[u] + compSize[v];
            if (cand > best[v]) {
                best[v] = cand;
                ways[v] = ways[u] % X;
            } else if (cand == best[v]) {
                int w = ways[v] + ways[u];
                ways[v] = w % X;
            }
        }
    }
    int K = 0;
    for (int i = 0; i < C; ++i) K = max(K, best[i]);
    int ansC = 0;
    for (int i = 0; i < C; ++i) {
        if (best[i] == K) ansC = (ansC + ways[i]) % X;
    }
    printf("%d\n%d\n", K, ansC);
    return 0;
}
