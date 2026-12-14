#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, rankValue;

    DSU(int n) : parent(n + 1), rankValue(n + 1, 0) {
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }

    int findRoot(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = findRoot(a);
        b = findRoot(b);
        if (a == b) return false;

        if (rankValue[a] < rankValue[b]) swap(a, b);
        parent[b] = a;
        if (rankValue[a] == rankValue[b]) ++rankValue[a];
        return true;
    }
};

struct Edge {
    int u, v;
    double w;

    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> x(n + 1), y(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> x[i] >> y[i];
    }

    vector<Edge> edges;
    edges.reserve(m + n * (n - 1) / 2);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges.push_back({u, v, 0.0});
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            long long dx = x[i] - x[j];
            long long dy = y[i] - y[j];
            double dist = sqrt((double)(dx * dx + dy * dy));
            edges.push_back({i, j, dist});
        }
    }

    sort(edges.begin(), edges.end());

    DSU dsu(n);
    double answer = 0.0;
    int used = 0;

    for (const Edge& e : edges) {
        if (dsu.unite(e.u, e.v)) {
            answer += e.w;
            ++used;
            if (used == n - 1) break;
        }
    }

    cout << fixed << setprecision(2) << answer << '\n';
    return 0;
}
