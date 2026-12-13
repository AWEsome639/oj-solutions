#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<pair<int,int>>> adj;
vector<int> par, depth, edgeId, dsu;

int find(int x) {
    while (dsu[x] != x) { dsu[x] = dsu[dsu[x]]; x = dsu[x]; }
    return x;
}

int main() {
    scanf("%d %d", &n, &m);
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int p, q; scanf("%d %d", &p, &q);
        adj[p].push_back({q, i});
        adj[q].push_back({p, i});
    }
    par.assign(n + 1, 0); depth.assign(n + 1, 0); edgeId.assign(n + 1, -1);
    vector<int> st; st.push_back(1); par[1] = 1;
    vector<int> it(n + 1, 0);
    while (!st.empty()) {
        int u = st.back();
        if (it[u] < (int)adj[u].size()) {
            pair<int,int> e = adj[u][it[u]++];
            int v = e.first, id = e.second;
            if (v == par[u]) continue;
            par[v] = u; depth[v] = depth[u] + 1; edgeId[v] = id;
            st.push_back(v);
        } else st.pop_back();
    }
    vector<tuple<int,int,int>> ex(m);
    for (int i = 0; i < m; i++) {
        int p, q, r; scanf("%d %d %d", &p, &q, &r);
        ex[i] = make_tuple(r, p, q);
    }
    sort(ex.begin(), ex.end());
    dsu.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) dsu[i] = i;
    vector<long long> ans(n - 1, -1);
    for (size_t k = 0; k < ex.size(); k++) {
        int r = get<0>(ex[k]), u = get<1>(ex[k]), v = get<2>(ex[k]);
        while (true) {
            int ru = find(u), rv = find(v);
            if (ru == rv) break;
            if (depth[ru] >= depth[rv]) {
                ans[edgeId[ru]] = r;
                dsu[ru] = par[ru];
            } else {
                ans[edgeId[rv]] = r;
                dsu[rv] = par[rv];
            }
        }
    }
    for (int i = 0; i < n - 1; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O((n+m) alpha(n) + m log m), Memory: O(n+m)
