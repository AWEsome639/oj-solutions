#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    if (adj[1].size() <= 1) {
        cout << 1 << '\n';
        return 0;
    }
    vector<int> parent(N + 1, 0), order;
    order.reserve(N);
    order.push_back(1);
    parent[1] = -1;
    for (size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<int> sub(N + 1, 1);
    for (int i = (int)order.size() - 1; i > 0; --i) {
        int u = order[i];
        sub[parent[u]] += sub[u];
    }
    int maxComp = 0;
    for (int v : adj[1]) maxComp = max(maxComp, sub[v]);
    // To make vertex 1 a leaf, delete every child-subtree except the largest one,
    // then delete vertex 1 itself: (N - 1 - maxComp) + 1 = N - maxComp operations.
    cout << (N - maxComp) << '\n';
    return 0;
}
