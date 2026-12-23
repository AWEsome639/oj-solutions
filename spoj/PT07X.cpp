#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Build a rooted tree iteratively to avoid deep recursion.
    vector<int> parent(n + 1, 0);
    vector<int> order;
    order.reserve(n);

    vector<int> st;
    st.push_back(1);
    parent[1] = -1;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);

        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }

    // dp0[u]: u not chosen
    // dp1[u]: u chosen
    vector<int> dp0(n + 1, 0), dp1(n + 1, 0);

    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        dp1[u] = 1;

        for (int v : adj[u]) {
            if (parent[v] != u) continue;
            dp0[u] += dp1[v];
            dp1[u] += min(dp0[v], dp1[v]);
        }
    }

    cout << min(dp0[1], dp1[1]) << '\n';
    return 0;
}
