#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n): p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};

int main() {
    int T;
    scanf("%d", &T);
    for (int tc = 1; tc <= T; ++tc) {
        int N, R;
        scanf("%d %d", &N, &R);
        vector<vector<pair<int, int> > > g(N + 1);
        vector<pair<int, int> > edges(R);
        for (int i = 0; i < R; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            edges[i] = {u, v};
            g[u].push_back({v, i});
            g[v].push_back({u, i});
        }

        vector<int> tin(N + 1, -1), low(N + 1, 0);
        vector<int> par(N + 1, -1), pedge(N + 1, -1), it(N + 1, 0);
        vector<bool> isBridge(R, false);
        int timer = 0;

        for (int s = 1; s <= N; ++s) {
            if (tin[s] != -1) continue;
            tin[s] = low[s] = timer++;
            vector<int> st;
            st.push_back(s);
            while (!st.empty()) {
                int u = st.back();
                if (it[u] < (int)g[u].size()) {
                    pair<int, int> e = g[u][it[u]++];
                    int v = e.first, id = e.second;
                    if (id == pedge[u]) continue;
                    if (tin[v] == -1) {
                        par[v] = u; pedge[v] = id;
                        tin[v] = low[v] = timer++;
                        st.push_back(v);
                    } else {
                        low[u] = min(low[u], tin[v]);
                    }
                } else {
                    st.pop_back();
                    if (par[u] != -1) {
                        int p = par[u];
                        low[p] = min(low[p], low[u]);
                        if (low[u] > tin[p]) isBridge[pedge[u]] = true;
                    }
                }
            }
        }

        DSU dsu(N + 1);
        for (int i = 0; i < R; ++i)
            if (!isBridge[i]) dsu.unite(edges[i].first, edges[i].second);

        vector<vector<int> > tree(N + 1);
        for (int i = 0; i < R; ++i) if (isBridge[i]) {
            int a = dsu.find(edges[i].first);
            int b = dsu.find(edges[i].second);
            tree[a].push_back(b);
            tree[b].push_back(a);
        }

        const int LOG = 19;
        vector<vector<int> > up(LOG, vector<int>(N + 1, 0));
        vector<int> dep(N + 1, 0);
        vector<bool> vis(N + 1, false);

        for (int s = 1; s <= N; ++s) {
            if (vis[s]) continue;
            vis[s] = true; up[0][s] = s; dep[s] = 0;
            vector<int> st;
            st.push_back(s);
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (int j = 1; j < LOG; ++j) up[j][u] = up[j - 1][up[j - 1][u]];
                for (int v : tree[u]) if (v != up[0][u]) {
                    dep[v] = dep[u] + 1;
                    up[0][v] = u;
                    vis[v] = true;
                    st.push_back(v);
                }
            }
        }

        auto lca = [&](int a, int b) {
            if (dep[a] < dep[b]) swap(a, b);
            int diff = dep[a] - dep[b];
            for (int j = 0; j < LOG; ++j) if ((diff >> j) & 1) a = up[j][a];
            if (a == b) return a;
            for (int j = LOG - 1; j >= 0; --j)
                if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
            return up[0][a];
        };

        int Q;
        scanf("%d", &Q);
        printf("Case %d:\n", tc);
        while (Q--) {
            int e, h;
            scanf("%d %d", &e, &h);
            int a = dsu.find(e), b = dsu.find(h);
            int c = lca(a, b);
            printf("%d\n", dep[a] + dep[b] - 2 * dep[c]);
        }
    }
    return 0;
}
