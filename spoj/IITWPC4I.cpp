#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (Union-Find) with path compression and union by rank
struct DSU {
    vector<int> parent, rank, has_milkman;
    DSU(int n, const vector<int>& milkman) : parent(n), rank(n, 0), has_milkman(milkman) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    // Returns true if merged, false if already in same set
    bool unite(int x, int y) {
        int xr = find(x), yr = find(y);
        if (xr == yr) return false;
        if (rank[xr] < rank[yr]) swap(xr, yr);
        parent[yr] = xr;
        has_milkman[xr] |= has_milkman[yr];
        if (rank[xr] == rank[yr]) ++rank[xr];
        return true;
    }
    bool component_has_milkman(int x) {
        return has_milkman[find(x)];
    }
};

struct Edge {
    int u, v;
    int64_t c;
    bool operator<(const Edge& other) const {
        return c < other.c;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> milkman(n);
        for (int i = 0; i < n; ++i) cin >> milkman[i];

        vector<Edge> edges(m);
        for (int i = 0; i < m; ++i) {
            int u, v;
            int64_t c;
            cin >> u >> v >> c;
            --u; --v;
            edges[i] = {u, v, c};
        }

        // Kruskal's algorithm variant
        sort(edges.begin(), edges.end());
        DSU dsu(n, milkman);

        int64_t total_cost = 0;
        for (const auto& e : edges) {
            int u = e.u, v = e.v;
            int ru = dsu.find(u), rv = dsu.find(v);
            if (ru == rv) continue;
            // Only connect if at least one of the two components does not have a milkman
            if (dsu.has_milkman[ru] && dsu.has_milkman[rv]) continue;
            dsu.unite(ru, rv);
            total_cost += e.c;
        }

        // After processing, check if every citizen is connected to some milkman
        bool possible = true;
        for (int i = 0; i < n; ++i) {
            if (!dsu.component_has_milkman(i)) {
                possible = false;
                break;
            }
        }
        if (possible) cout << total_cost << '\n';
        else cout << "impossible\n";
    }
    return 0;
}
