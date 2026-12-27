#include <bits/stdc++.h>
using namespace std;

// Edge structure
struct Edge {
    int u, v, c;
    bool operator<(const Edge& other) const {
        return c < other.c;
    }
};

// Disjoint Set Union (Union-Find)
struct DSU {
    vector<int> fa;
    DSU(int n) : fa(n+1) {
        for (int i = 1; i <= n; ++i) fa[i] = i;
    }
    int find(int x) {
        if (fa[x] != x) fa[x] = find(fa[x]);
        return fa[x];
    }
    bool unite(int x, int y) {
        int fx = find(x), fy = find(y);
        if (fx == fy) return false;
        fa[fx] = fy;
        return true;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].c;
    }
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    int cnt = 0, maxc = 0;
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            ++cnt;
            if (e.c > maxc) maxc = e.c;
            if (cnt == n-1) break;
        }
    }
    cout << cnt << " " << maxc << endl;
    return 0;
}
