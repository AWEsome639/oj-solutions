#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    vector<vector<pair<int,int>>> g(n + 1);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back({b, i});
        g[b].push_back({a, i});
    }
    int LOG = 1;
    while ((1 << LOG) <= n) LOG++;
    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> par(n + 1, 0), dep(n + 1, 0), dfn(n + 1, 0), pedge(n + 1, 0);
    vector<int> preorder; preorder.reserve(n);
    int timer = 0;
    vector<pair<int,int>> st;
    st.push_back({1, 0});
    par[1] = 0; dep[1] = 0;
    while (!st.empty()) {
        int u = st.back().first, &idx = st.back().second;
        if (idx == 0) dfn[u] = ++timer, preorder.push_back(u);
        if (idx < (int)g[u].size()) {
            pair<int,int> e = g[u][idx++];
            int v = e.first;
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; pedge[v] = e.second;
            st.push_back({v, 0});
        } else {
            st.pop_back();
        }
    }
    for (int i = 1; i <= n; i++) up[0][i] = par[i];
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= n; i++)
            up[j][i] = up[j-1][up[j-1][i]];
    auto lca = [&](int a, int b) {
        if (dep[a] < dep[b]) swap(a, b);
        int d = dep[a] - dep[b];
        for (int j = 0; j < LOG; j++) if ((d >> j) & 1) a = up[j][a];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--)
            if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
        return up[0][a];
    };
    vector<long long> delta(n + 1, 0);
    for (int qq = 0; qq < m; qq++) {
        int s; scanf("%d", &s);
        vector<int> v(s);
        for (int i = 0; i < s; i++) { scanf("%d", &v[i]); delta[v[i]]++; }
        sort(v.begin(), v.end(), [&](int a, int b) { return dfn[a] < dfn[b]; });
        for (int i = 0; i < s; i++) {
            int u = v[i], w = v[(i + 1) % s];
            delta[lca(u, w)]--;
        }
    }
    vector<long long> sub(n + 1, 0);
    for (int idx = n - 1; idx >= 0; idx--) {
        int u = preorder[idx];
        sub[u] += delta[u];
        if (par[u]) sub[par[u]] += sub[u];
    }
    vector<int> ans;
    for (int u = 2; u <= n; u++)
        if (sub[u] >= k) ans.push_back(pedge[u]);
    sort(ans.begin(), ans.end());
    printf("%d\n", (int)ans.size());
    for (int i = 0; i < (int)ans.size(); i++) {
        printf("%d%c", ans[i], i + 1 == (int)ans.size() ? '\n' : ' ');
    }
    if (ans.empty()) printf("\n");
    return 0;
}
// Time: O((n + S) log n), Memory: O(n log n)
