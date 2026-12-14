#include <bits/stdc++.h>
using namespace std;

struct Edge { int u, v; long long w; };

int N, M;
vector<long long> H;
vector<vector<pair<int,long long>>> adj;
vector<char> reach;

struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { for (int i = 0; i < n; i++) p[i] = i; }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

int main() {
    scanf("%d %d", &N, &M);
    H.resize(N + 1);
    adj.resize(N + 1);
    reach.assign(N + 1, 0);
    vector<Edge> edges(M);
    for (int i = 1; i <= N; i++) scanf("%lld", &H[i]);
    for (int i = 0; i < M; i++) {
        int u, v; long long w;
        scanf("%d %d %lld", &u, &v, &w);
        edges[i] = {u, v, w};
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    // iterative DFS: u -> v allowed iff H[u] >= H[v]
    vector<int> stk;
    stk.push_back(1);
    reach[1] = 1;
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        for (auto &pr : adj[u]) {
            int v = pr.first;
            if (!reach[v] && H[u] >= H[v]) {
                reach[v] = 1;
                stk.push_back(v);
            }
        }
    }
    int cnt = 0;
    for (int i = 1; i <= N; i++) cnt += reach[i];
    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
    DSU dsu(N + 1);
    long long total = 0;
    for (auto &e : edges) {
        if (!reach[e.u] || !reach[e.v]) continue;
        // traversable in at least one direction by height
        if (H[e.u] < H[e.v] && H[e.v] < H[e.u]) continue;
        if (dsu.unite(e.u, e.v)) total += e.w;
    }
    printf("%d %lld\n", cnt, total);
    return 0;
}
// Time: O(M log M), Memory: O(N + M)
