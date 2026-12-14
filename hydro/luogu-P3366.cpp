#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    vector<int> rankValue;

    DSU(int n) {
        parent.resize(n + 1);
        rankValue.assign(n + 1, 0);
        for (int i = 0; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int findRoot(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        int ra = findRoot(a);
        int rb = findRoot(b);
        if (ra == rb) {
            return false;
        }

        if (rankValue[ra] < rankValue[rb]) {
            swap(ra, rb);
        }
        parent[rb] = ra;
        if (rankValue[ra] == rankValue[rb]) {
            ++rankValue[ra];
        }
        return true;
    }
};

struct Edge {
    int u;
    int v;
    int w;

    bool operator<(const Edge &other) const {
        return w < other.w;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }

    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end());

    DSU dsu(n);
    long long total = 0;
    int used = 0;

    for (int i = 0; i < m; ++i) {
        if (dsu.unite(edges[i].u, edges[i].v)) {
            total += edges[i].w;
            ++used;
            if (used == n - 1) {
                break;
            }
        }
    }

    if (used == n - 1) {
        cout << total << '\n';
    } else {
        cout << "orz\n";
    }

    return 0;
}
