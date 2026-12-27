#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (Union-Find) structure
struct DSU {
    vector<int> fa;
    DSU(int n) : fa(n) {
        for (int i = 0; i < n; ++i) fa[i] = i;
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

struct Edge {
    int u, v;
    double w;
    bool operator<(const Edge& rhs) const {
        return w < rhs.w;
    }
};

int main() {
    int N, K;
    scanf("%d%d", &N, &K);
    vector<pair<int, int>> pts(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d%d", &pts[i].first, &pts[i].second);
    }
    vector<Edge> edges;
    // Build all pairwise edges
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int dx = pts[i].first - pts[j].first;
            int dy = pts[i].second - pts[j].second;
            double dist = sqrt(dx * dx + dy * dy);
            edges.push_back({i, j, dist});
        }
    }
    sort(edges.begin(), edges.end());
    DSU dsu(N);
    int cnt = N;
    double ans = 0.0;
    // Kruskal's algorithm: stop when there are K clusters
    for (const auto& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            if (cnt == K) {
                ans = e.w;
                break;
            }
            --cnt;
        }
    }
    printf("%.2f\n", ans);
    return 0;
}
