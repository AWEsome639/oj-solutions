#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, rev, cap;
    };

    int n;
    vector<vector<Edge>> graph;
    vector<int> level, iter;

    Dinic(int n) : n(n), graph(n), level(n), iter(n) {}

    void addEdge(int from, int to, int cap) {
        Edge forward = {to, (int)graph[to].size(), cap};
        Edge backward = {from, (int)graph[from].size(), 0};
        graph[from].push_back(forward);
        graph[to].push_back(backward);
    }

    bool bfs(int source, int sink) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[source] = 0;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            for (const Edge &e : graph[v]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[sink] != -1;
    }

    int dfs(int v, int sink, int flow) {
        if (v == sink) return flow;

        for (int &i = iter[v]; i < (int)graph[v].size(); ++i) {
            Edge &e = graph[v][i];

            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                int pushed = dfs(e.to, sink, min(flow, e.cap));

                if (pushed > 0) {
                    e.cap -= pushed;
                    graph[e.to][e.rev].cap += pushed;
                    return pushed;
                }
            }
        }

        return 0;
    }

    int maxFlow(int source, int sink) {
        int result = 0;
        const int INF = 1000000000;

        while (bfs(source, sink)) {
            fill(iter.begin(), iter.end(), 0);

            while (true) {
                int pushed = dfs(source, sink, INF);
                if (pushed == 0) break;
                result += pushed;
            }
        }

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        cin >> n >> m;

        if (n == 0 && m == 0) break;

        int source = 0;
        int sink = n + 1;
        Dinic dinic(n + 2);

        for (int i = 1; i <= n; ++i) {
            int belief;
            cin >> belief;

            if (belief == 1) {
                // Cost 1 if this guard votes 0.
                dinic.addEdge(source, i, 1);
            } else {
                // Cost 1 if this guard votes 1.
                dinic.addEdge(i, sink, 1);
            }
        }

        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;

            // Cost 1 if these two friends vote differently.
            dinic.addEdge(u, v, 1);
            dinic.addEdge(v, u, 1);
        }

        cout << dinic.maxFlow(source, sink) << '\n';
    }

    return 0;
}
