#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Map each handle string to a unique integer id
    unordered_map<string, int> id;
    id.reserve(2 * N + 1);
    int next_id = 0;

    auto get_id = [&](const string& s) -> int {
        auto it = id.find(s);
        if (it != id.end()) return it->second;
        id[s] = next_id;
        return next_id++;
    };

    vector<int> from(N), to(N);
    for (int i = 0; i < N; ++i) {
        string s, t;
        cin >> s >> t;
        from[i] = get_id(s);
        to[i] = get_id(t);
    }

    int V = next_id;
    // Build directed graph: edge from[i] -> to[i]
    vector<vector<int>> adj(V);
    vector<int> indeg(V, 0);
    for (int i = 0; i < N; ++i) {
        adj[from[i]].push_back(to[i]);
        indeg[to[i]]++;
    }

    // Kahn's topological sort
    queue<int> q;
    for (int v = 0; v < V; ++v) {
        if (indeg[v] == 0) q.push(v);
    }

    int processed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        processed++;
        for (int v : adj[u]) {
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }

    // If all nodes processed, graph is a DAG -> Yes
    // Otherwise there is a cycle -> No
    if (processed == V) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
