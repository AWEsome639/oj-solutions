#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

struct DSU {
    vector<int> parent, rankv;
    DSU(int n) {
        parent.resize(n + 1);
        rankv.resize(n + 1, 0);
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (rankv[a] < rankv[b]) swap(a, b);
        parent[b] = a;
        if (rankv[a] == rankv[b]) rankv[a]++;
    }
    bool connected(int a, int b) {
        return find(a) == find(b);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    int s, t;
    cin >> s >> t;

    sort(edges.begin(), edges.end());

    long long best_num = -1, best_den = -1;

    for (int i = 0; i < m; ++i) {
        DSU dsu(n);
        for (int j = i; j < m; ++j) {
            dsu.unite(edges[j].u, edges[j].v);
            if (dsu.connected(s, t)) {
                long long num = edges[j].w;
                long long den = edges[i].w;
                if (best_num == -1 || num * best_den < best_num * den) {
                    best_num = num;
                    best_den = den;
                }
                break;
            }
        }
    }

    if (best_num == -1) {
        cout << "IMPOSSIBLE\n";
    } else {
        long long g = __gcd(best_num, best_den);
        best_num /= g;
        best_den /= g;
        if (best_den == 1) {
            cout << best_num << "\n";
        } else {
            cout << best_num << "/" << best_den << "\n";
        }
    }

    return 0;
}
