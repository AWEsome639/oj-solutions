#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<vector<int>> adj(N + 1), radj(N + 1);
    for (int i = 0; i < M; ++i) {
        int A, B;
        scanf("%d %d", &A, &B);
        adj[A].push_back(B);
        radj[B].push_back(A);
    }
    vector<char> vis(N + 1, 0);
    vector<int> order;
    order.reserve(N);
    for (int s = 1; s <= N; ++s) {
        if (vis[s]) continue;
        vector<pair<int,int>> st;
        st.push_back({s, 0});
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back().first;
            int &idx = st.back().second;
            if (idx < (int)adj[u].size()) {
                int v = adj[u][idx++];
                if (!vis[v]) { vis[v] = 1; st.push_back({v, 0}); }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    vector<int> comp(N + 1, -1);
    int C = 0;
    vector<int> compSize;
    for (int ii = N - 1; ii >= 0; --ii) {
        int s = order[ii];
        if (comp[s] != -1) continue;
        int sz = 0;
        stack<int> st;
        st.push(s);
        comp[s] = C;
        while (!st.empty()) {
            int u = st.top(); st.pop();
            ++sz;
            for (int v : radj[u]) if (comp[v] == -1) { comp[v] = C; st.push(v); }
        }
        compSize.push_back(sz);
        ++C;
    }
    vector<vector<int>> dag(C);
    for (int u = 1; u <= N; ++u) {
        for (int v : adj[u]) {
            int cu = comp[u], cv = comp[v];
            if (cu != cv) dag[cu].push_back(cv);
        }
    }
    vector<int> indeg(C, 0);
    for (int u = 0; u < C; ++u) {
        sort(dag[u].begin(), dag[u].end());
        dag[u].erase(unique(dag[u].begin(), dag[u].end()), dag[u].end());
        for (int v : dag[u]) indeg[v]++;
    }
    vector<int> topo;
    topo.reserve(C);
    queue<int> q;
    for (int u = 0; u < C; ++u) if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        topo.push_back(u);
        for (int v : dag[u]) if (--indeg[v] == 0) q.push(v);
    }
    int W = (C + 63) / 64;
    vector<vector<uint64_t>> reach(C, vector<uint64_t>(W, 0));
    for (int i = C - 1; i >= 0; --i) {
        int u = topo[i];
        reach[u][u >> 6] |= 1ULL << (u & 63);
        for (int v : dag[u]) {
            for (int w = 0; w < W; ++w) reach[u][w] |= reach[v][w];
        }
    }
    int best = 0;
    for (int u = 0; u < C; ++u) {
        int cnt = 0;
        for (int w = 0; w < W; ++w) {
            uint64_t x = reach[u][w];
            while (x) {
                int b = __builtin_ctzll(x);
                int idx = (w << 6) + b;
                if (idx < C) cnt += compSize[idx];
                x &= x - 1;
            }
        }
        if (cnt > best) best = cnt;
    }
    printf("%d\n", best);
    return 0;
}
