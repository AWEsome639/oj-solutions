#include <bits/stdc++.h>
using namespace std;

// Union-Find (Disjoint Set Union) structure
struct UnionFind {
    vector<int> par;
    UnionFind(int n) : par(n) {
        for (int i = 0; i < n; ++i) par[i] = i;
    }
    int find(int x) {
        if (par[x] == x) return x;
        return par[x] = find(par[x]);
    }
    void unite(int x, int y) {
        x = find(x); y = find(y);
        if (x != y) par[y] = x;
    }
    bool same(int x, int y) {
        return find(x) == find(y);
    }
};

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> a(M);
    for (int i = 0; i < M; ++i) cin >> a[i];

    // Build the graph using Union-Find
    UnionFind uf(N);
    for (int i = 0; i < M; ++i) {
        int u = a[i] - 1;
        int v = a[i];
        uf.unite(u, v);
    }

    // For each component, collect its vertices
    vector<vector<int>> comp(N);
    for (int i = 0; i < N; ++i) {
        comp[uf.find(i)].push_back(i);
    }

    // Track unread numbers
    vector<bool> read(N, false);
    vector<int> ans;

    int cnt = 0;
    while (cnt < N) {
        // Find the minimum unread integer
        int x = -1;
        for (int i = 0; i < N; ++i) {
            if (!read[i]) {
                x = i;
                break;
            }
        }
        // Get the component containing x
        int root = uf.find(x);
        vector<int> nodes;
        for (int v : comp[root]) {
            if (!read[v]) nodes.push_back(v);
        }
        // Read all in descending order
        sort(nodes.rbegin(), nodes.rend());
        for (int v : nodes) {
            ans.push_back(v + 1);
            read[v] = true;
            ++cnt;
        }
    }

    for (int i = 0; i < N; ++i) {
        if (i) cout << " ";
        cout << ans[i];
    }
    cout << endl;
    return 0;
}
