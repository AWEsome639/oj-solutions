#include <bits/stdc++.h>
using namespace std;

static pair<int, int> bfs(int start, const vector<vector<int>>& graph) {
    vector<int> dist(graph.size(), -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    int farNode = start;
    int farDist = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);

                if (dist[v] > farDist) {
                    farDist = dist[v];
                    farNode = v;
                }
            }
        }
    }

    return make_pair(farNode, farDist);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<vector<int>> graph(n + 1);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    pair<int, int> first = bfs(1, graph);
    pair<int, int> second = bfs(first.first, graph);

    cout << second.second << '\n';
    return 0;
}
