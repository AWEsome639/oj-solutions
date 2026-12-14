#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v; long long w; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; long long L;
    cin >> n >> m >> L;
    vector<long long> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.w < b.w;
    });

    vector<int> parent(n + 1), sz(n + 1, 1);
    vector<vector<long long>> col(n + 1);
    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
        col[i] = {c[i]};
    }
    function<int(int)> find = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };

    long long ans = 0;
    for (const Edge &e : edges) {
        int a = find(e.u), b = find(e.v);
        if (a == b) continue;
        if (sz[a] < sz[b]) swap(a, b);
        // count friendly pairs across a and b
        long long friendly = 0;
        for (long long x : col[b]) {
            // colors <= x-L
            auto it1 = lower_bound(col[a].begin(), col[a].end(), x - L + 1);
            long long le = it1 - col[a].begin();
            // colors >= x+L
            auto it2 = lower_bound(col[a].begin(), col[a].end(), x + L);
            long long ge = col[a].end() - it2;
            friendly += le + ge;
        }
        ans += friendly * e.w;
        // merge sorted vectors
        vector<long long> merged;
        merged.reserve(col[a].size() + col[b].size());
        merge(col[a].begin(), col[a].end(), col[b].begin(), col[b].end(),
              back_inserter(merged));
        col[a].swap(merged);
        col[b].clear(); col[b].shrink_to_fit();
        parent[b] = a;
        sz[a] += sz[b];
    }
    cout << ans << "\n";
    return 0;
}
// Time: O((n+m) log n + n log^2 n), Memory: O(n+m)
