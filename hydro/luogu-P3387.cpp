#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> w(n);
    for (int i = 0; i < n; ++i) cin >> w[i];

    vector<vector<int>> g(n), rg(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    // First pass: get finishing order on the original graph.
    vector<char> vis(n, 0);
    vector<int> order;
    order.reserve(n);
    vector<int> st;
    st.reserve(n);
    vector<int> it(n, 0);

    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        vis[s] = 1;
        st.push_back(s);

        while (!st.empty()) {
            int v = st.back();
            if (it[v] < (int)g[v].size()) {
                int to = g[v][it[v]++];
                if (!vis[to]) {
                    vis[to] = 1;
                    st.push_back(to);
                }
            } else {
                order.push_back(v);
                st.pop_back();
            }
        }
    }

    // Second pass: find SCCs on the reversed graph.
    vector<int> comp(n, -1);
    vector<long long> scc_sum;
    scc_sum.reserve(n);

    st.clear();

    for (int i = n - 1; i >= 0; --i) {
        int s = order[i];
        if (comp[s] != -1) continue;

        int cid = (int)scc_sum.size();
        long long total = 0;
        comp[s] = cid;
        st.push_back(s);

        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            total += w[v];

            for (int to : rg[v]) {
                if (comp[to] == -1) {
                    comp[to] = cid;
                    st.push_back(to);
                }
            }
        }

        scc_sum.push_back(total);
    }

    // Build the condensation DAG.
    int k = (int)scc_sum.size();
    vector<vector<int>> dag(k);
    vector<int> indeg(k, 0);

    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            int cu = comp[u];
            int cv = comp[v];
            if (cu != cv) {
                dag[cu].push_back(cv);
                ++indeg[cv];
            }
        }
    }

    // Longest path on the DAG.
    vector<long long> dp = scc_sum;
    queue<int> q;

    for (int i = 0; i < k; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    long long ans = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        ans = max(ans, dp[u]);

        for (int v : dag[u]) {
            dp[v] = max(dp[v], dp[u] + scc_sum[v]);
            if (--indeg[v] == 0) q.push(v);
        }
    }

    cout << ans << '\n';
    return 0;
}
