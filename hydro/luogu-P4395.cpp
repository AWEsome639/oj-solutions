#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<vector<int>> g(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    if (N == 1) {
        cout << 1 << '\n';
        return 0;
    }

    // In an optimal coloring, a vertex with color c needs a neighbor
    // of every color 1..c-1, so the number of vertices is at least 2^(c-1).
    // For N <= 10000, colors above 20 are never needed.
    const int K = 20;

    vector<int> parent(N + 1, 0);
    vector<int> order;
    order.reserve(N);

    vector<int> st;
    st.push_back(1);
    parent[1] = -1;

    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);

        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }

    // dp[u][c] = minimum total value in the subtree of u,
    // when u itself is assigned value c.
    vector<vector<int>> dp(N + 1, vector<int>(K + 1, 0));

    for (int idx = (int)order.size() - 1; idx >= 0; --idx) {
        int u = order[idx];

        for (int c = 1; c <= K; ++c) {
            int cur = c;

            for (int v : g[u]) {
                if (parent[v] != u) continue;

                int best = INT_MAX;
                for (int d = 1; d <= K; ++d) {
                    if (d == c) continue;
                    best = min(best, dp[v][d]);
                }

                cur += best;
            }

            dp[u][c] = cur;
        }
    }

    int ans = INT_MAX;
    for (int c = 1; c <= K; ++c) {
        ans = min(ans, dp[1][c]);
    }

    cout << ans << '\n';
    return 0;
}
