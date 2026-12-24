#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> par, sz;
    DSU(int n) : par(n), sz(n, 1) { for (int i = 0; i < n; ++i) par[i] = i; }
    int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
    void unite(int x, int y) { x = find(x); y = find(y); if (x == y) return; if (sz[x] < sz[y]) swap(x, y); par[y] = x; sz[x] += sz[y]; }
};
int main() {
    int N, M, R, E;
    while (cin >> N >> M >> R >> E) {
        DSU dsu(N);
        vector<pair<int,int>> edges(M);
        for (int i = 0; i < M; ++i) { int a, b; cin >> a >> b; --a; --b; edges[i] = {a, b}; dsu.unite(a, b); }
        vector<int> sz(N, 0), deg(N, 0);
        for (int i = 0; i < N; ++i) sz[dsu.find(i)]++;
        for (auto &e : edges) deg[dsu.find(e.first)] += 2;
        long long total = 0;
        for (int i = 0; i < N; ++i) {
            if (dsu.find(i) != i) continue;
            long long s = sz[i];
            long long existing = deg[i] / 2;
            long long missing = s * (s - 1) / 2 - existing;
            long long costStadium = s * E;
            long long costEdges = missing * R;
            total += min(costStadium, costEdges);
        }
        cout << total << '\n';
    }
    return 0;
}
