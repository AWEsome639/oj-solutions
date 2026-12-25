#include <bits/stdc++.h>
using namespace std;

// ABC393 C: remove minimum edges so the undirected graph is simple.
// Every self-loop must be removed, and for each distinct unordered pair
// of distinct vertices only one copy may remain. So the answer is
// M - (number of distinct non-loop unordered edges).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<pair<int, int>> edges;
    edges.reserve(M);
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        if (u == v) continue; // self-loop: always removed
        if (u > v) swap(u, v);
        edges.emplace_back(u, v);
    }
    sort(edges.begin(), edges.end());
    edges.erase(unique(edges.begin(), edges.end()), edges.end());
    cout << (long long)M - (long long)edges.size() << '\n';
    return 0;
}
