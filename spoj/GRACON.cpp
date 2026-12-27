#include <bits/stdc++.h>
// DSU (Disjoint Set Union) implementation
struct DSU {
    std::vector<int> parent, rank;
    DSU(int n) : parent(n+1), rank(n+1, 0) {
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int x, int y) {
        int xr = find(x), yr = find(y);
        if (xr == yr) return;
        if (rank[xr] < rank[yr]) parent[xr] = yr;
        else {
            parent[yr] = xr;
            if (rank[xr] == rank[yr]) ++rank[xr];
        }
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        DSU dsu(n);
        for (int i = 0; i < m; ++i) {
            int a, b;
            std::cin >> a >> b;
            dsu.unite(a, b);
        }
        // Count unique roots
        std::set<int> roots;
        for (int i = 1; i <= n; ++i) {
            roots.insert(dsu.find(i));
        }
        if (roots.size() == 1) std::cout << "YES\n";
        else std::cout << "NO\n";
    }
    return 0;
}
