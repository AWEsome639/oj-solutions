#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
};

struct Constraint {
    int from, to, w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<Edge> edges(m);
    vector<vector<int>> g(n + 1), rg(n + 1);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    vector<char> fromStart(n + 1, 0), toFinish(n + 1, 0);
    vector<int> st;

    fromStart[1] = 1;
    st.push_back(1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : g[u]) {
            if (!fromStart[v]) {
                fromStart[v] = 1;
                st.push_back(v);
            }
        }
    }

    if (!fromStart[n]) {
        cout << -1 << '\n';
        return 0;
    }

    toFinish[n] = 1;
    st.push_back(n);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        for (int v : rg[u]) {
            if (!toFinish[v]) {
                toFinish[v] = 1;
                st.push_back(v);
            }
        }
    }

    vector<char> useful(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (fromStart[i] && toFinish[i]) useful[i] = 1;
    }

    // For every useful edge u -> v we need 1 <= d[v] - d[u] <= 9.
    // This becomes a system of difference constraints.
    vector<Constraint> cons;
    cons.reserve(2 * m);

    for (const Edge &e : edges) {
        int u = e.u, v = e.v;
        if (useful[u] && useful[v]) {
            cons.push_back({u, v, 9});
            cons.push_back({v, u, -1});
        }
    }

    // Bellman-Ford with all distances initialized to zero,
    // equivalent to adding a super source.
    vector<int> dist(n + 1, 0);
    bool negativeCycle = false;

    for (int it = 1; it <= n; ++it) {
        bool changed = false;
        for (const Constraint &c : cons) {
            if (dist[c.to] > dist[c.from] + c.w) {
                dist[c.to] = dist[c.from] + c.w;
                changed = true;
            }
        }
        if (!changed) break;
        if (it == n) negativeCycle = true;
    }

    if (negativeCycle) {
        cout << -1 << '\n';
        return 0;
    }

    vector<int> d(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (useful[i]) d[i] = dist[i] - dist[1];
    }

    for (const Edge &e : edges) {
        if (useful[e.u] && useful[e.v]) {
            int w = d[e.v] - d[e.u];
            if (w < 1 || w > 9) {
                cout << -1 << '\n';
                return 0;
            }
        }
    }

    cout << n << ' ' << m << '\n';
    for (const Edge &e : edges) {
        int w = 1;
        if (useful[e.u] && useful[e.v]) {
            w = d[e.v] - d[e.u];
        }
        cout << e.u << ' ' << e.v << ' ' << w << '\n';
    }

    return 0;
}
