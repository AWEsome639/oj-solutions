#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
        deg[a]++;
        deg[b]++;
    }
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    vector<char> vis(n + 1, 0);
    stack<int> st;
    st.push(1);
    vis[1] = 1;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        order.push_back(u);
        for (int v : g[u]) if (!vis[v]) {
            vis[v] = 1;
            parent[v] = u;
            st.push(v);
        }
    }
    vector<long long> down(n + 1, 0);
    long long ans = 0;
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = order[idx];
        long long best1 = 0, best2 = 0;
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            long long val = down[v] - 2;
            if (val > best1) { best2 = best1; best1 = val; }
            else if (val > best2) { best2 = val; }
        }
        long long arm1 = max(0LL, best1);
        long long arm2 = max(0LL, best2);
        down[u] = deg[u] + arm1;
        ans = max(ans, (long long)deg[u] + arm1 + arm2);
        ans = max(ans, down[u]);
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n), Memory: O(n)
