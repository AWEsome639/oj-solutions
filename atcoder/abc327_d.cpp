#include <bits/stdc++.h>
using namespace std;

// Union-Find with parity (bipartite check)
struct UnionFind {
    vector<int> parent, rank, parity;
    // parent[i]: parent of i
    // parity[i]: parity from i to its root (0 or 1)
    UnionFind(int n) : parent(n), rank(n, 0), parity(n, 0) {
        for (int i = 0; i < n; ++i) parent[i] = i;
    }
    // Find root of x, updating parity[x] to be parity from x to root
    int find(int x) {
        if (parent[x] == x) return x;
        int orig_parent = parent[x];
        parent[x] = find(parent[x]);
        parity[x] ^= parity[orig_parent];
        return parent[x];
    }
    // Unite x and y with constraint: parity between x and y is val (i.e., parity[x] ^ parity[y] == val)
    // Return false if contradiction detected
    bool unite(int x, int y, int val) {
        int rx = find(x), ry = find(y);
        int px = parity[x], py = parity[y];
        if (rx == ry) {
            // Check if parity constraint is satisfied
            return ((px ^ py) == val);
        }
        // Union by rank
        if (rank[rx] < rank[ry]) {
            swap(rx, ry);
            swap(px, py);
        }
        parent[ry] = rx;
        // Set parity[ry]: parity from ry to rx
        // px ^ parity[x->rx] == parity[x->root]
        // py ^ parity[y->ry] == parity[y->root]
        // We want: (px ^ py) == val, so parity[ry] = px ^ py ^ val
        parity[ry] = px ^ py ^ val;
        if (rank[rx] == rank[ry]) ++rank[rx];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    cin >> N >> M;
    vector<int> A(M), B(M);
    for (int i = 0; i < M; ++i) cin >> A[i];
    for (int i = 0; i < M; ++i) cin >> B[i];
    UnionFind uf(N + 1); // 1-based
    bool ok = true;
    for (int i = 0; i < M; ++i) {
        int u = A[i], v = B[i];
        if (u == v) {
            // X_u != X_u is impossible
            ok = false;
            break;
        }
        if (!uf.unite(u, v, 1)) {
            ok = false;
            break;
        }
    }
    cout << (ok ? "Yes" : "No") << '\n';
    return 0;
}
