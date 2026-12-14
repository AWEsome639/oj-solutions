#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> g;
vector<int> par, sz, depth, down, up;
vector<long long> sumDist;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    g.assign(n + 1, {});
    for (int i = 0; i < n - 1; ++i) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    par.assign(n + 1, 0);
    sz.assign(n + 1, 0);
    depth.assign(n + 1, 0);
    down.assign(n + 1, 0);
    up.assign(n + 1, 0);
    sumDist.assign(n + 1, 0);
    vector<int> order;
    order.reserve(n);
    stack<int> st;
    st.push(1);
    par[1] = -1;
    while (!st.empty()) {
        int u = st.top(); st.pop();
        order.push_back(u);
        for (int v : g[u]) {
            if (v == par[u]) continue;
            par[v] = u;
            depth[v] = depth[u] + 1;
            st.push(v);
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        down[u] = 0;
        for (int v : g[u]) {
            if (v == par[u]) continue;
            sz[u] += sz[v];
            down[u] = max(down[u], down[v] + 1);
        }
    }
    long long sd1 = 0;
    for (int u = 1; u <= n; ++u) sd1 += depth[u];
    sumDist[1] = sd1;
    for (int u : order) {
        int best1 = -1, best2 = -1, bestChild = -1;
        for (int v : g[u]) {
            if (v == par[u]) continue;
            int val = down[v] + 1;
            if (val > best1) { best2 = best1; best1 = val; bestChild = v; }
            else if (val > best2) best2 = val;
        }
        for (int v : g[u]) {
            if (v == par[u]) continue;
            int sib = (v == bestChild) ? best2 : best1;
            int base = max(up[u], sib);
            up[v] = 1 + (base < 0 ? 0 : base);
            sumDist[v] = sumDist[u] - sz[v] + (n - sz[v]);
        }
    }
    for (int u = 1; u <= n; ++u) {
        int maxB = 0;
        for (int v : g[u]) {
            if (v == par[u]) maxB = max(maxB, n - sz[u]);
            else maxB = max(maxB, sz[v]);
        }
        if (2 * maxB > n) { cout << -1 << '\n'; continue; }
        int ecc = max(down[u], up[u]);
        long long ans = 2LL * sumDist[u] - ecc;
        cout << ans << '\n';
    }
    return 0;
}
// Time: O(n), Memory: O(n)
