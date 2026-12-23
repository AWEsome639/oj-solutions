#include <bits/stdc++.h>
using namespace std;

// Disjoint set union with path halving and union by rank
struct DSU {
    vector<int> parent, rankv;
    explicit DSU(int n) : parent(n + 1), rankv(n + 1, 0) {
        for (int i = 0; i <= n; ++i) parent[i] = i;
    }
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    // Returns false if a and b are already in the same set (edge closes a cycle)
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rankv[a] < rankv[b]) swap(a, b);
        parent[b] = a;
        if (rankv[a] == rankv[b]) ++rankv[a];
        return true;
    }
};

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    DSU dsu(n);
    int components = n;
    bool acyclic = true;

    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        if (!dsu.unite(u, v)) acyclic = false;  // cycle (also catches self loops)
        else --components;
    }

    // A tree: exactly n-1 edges, no cycle, and all nodes in one component
    bool isTree = acyclic && (m == n - 1) && (components == 1);
    printf(isTree ? "YES\n" : "NO\n");
    return 0;
}
