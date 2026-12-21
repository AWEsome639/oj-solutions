#include <bits/stdc++.h>
using namespace std;

struct MinCostMaxFlow {
    struct Edge {
        int to;
        int cap;
        int cost;
        int rev;
    };

    int n;
    vector<vector<Edge> > graph;

    explicit MinCostMaxFlow(int n) : n(n), graph(n) {}

    void addEdge(int u, int v, int cap, int cost) {
        Edge a;
        a.to = v;
        a.cap = cap;
        a.cost = cost;
        a.rev = (int)graph[v].size();

        Edge b;
        b.to = u;
        b.cap = 0;
        b.cost = -cost;
        b.rev = (int)graph[u].size();

        graph[u].push_back(a);
        graph[v].push_back(b);
    }

    pair<int, long long> run(int s, int t, int need) {
        const long long INF = (1LL << 60);
        long long totalCost = 0;
        int totalFlow = 0;

        vector<long long> dist(n);
        vector<int> prevNode(n), prevEdge(n);
        vector<char> inQueue(n);

        while (totalFlow < need) {
            fill(dist.begin(), dist.end(), INF);
            fill(inQueue.begin(), inQueue.end(), 0);

            queue<int> q;
            dist[s] = 0;
            q.push(s);
            inQueue[s] = 1;

            while (!q.empty()) {
                int u = q.front();
                q.pop();
                inQueue[u] = 0;

                for (int i = 0; i < (int)graph[u].size(); ++i) {
                    const Edge &e = graph[u][i];
                    if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        prevNode[e.to] = u;
                        prevEdge[e.to] = i;
                        if (!inQueue[e.to]) {
                            inQueue[e.to] = 1;
                            q.push(e.to);
                        }
                    }
                }
            }

            if (dist[t] == INF) {
                break;
            }

            int add = need - totalFlow;
            for (int v = t; v != s; v = prevNode[v]) {
                add = min(add, graph[prevNode[v]][prevEdge[v]].cap);
            }

            for (int v = t; v != s; v = prevNode[v]) {
                Edge &e = graph[prevNode[v]][prevEdge[v]];
                e.cap -= add;
                graph[v][e.rev].cap += add;
            }

            totalFlow += add;
            totalCost += 1LL * add * dist[t];
        }

        return make_pair(totalFlow, totalCost);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) {
        return 0;
    }

    vector<int> leftEnd(n), rightEnd(n), coords;
    coords.reserve(2 * n);

    for (int i = 0; i < n; ++i) {
        cin >> leftEnd[i] >> rightEnd[i];
        coords.push_back(leftEnd[i]);
        coords.push_back(rightEnd[i]);
    }

    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    int m = (int)coords.size();
    int source = 0;
    int sink = m - 1;

    MinCostMaxFlow mcmf(m);

    // Consecutive coordinate points can carry at most k intervals.
    for (int i = 0; i + 1 < m; ++i) {
        mcmf.addEdge(i, i + 1, k, 0);
    }

    // Choosing interval [l, r] gives profit r - l.
    for (int i = 0; i < n; ++i) {
        int u = (int)(lower_bound(coords.begin(), coords.end(), leftEnd[i]) - coords.begin());
        int v = (int)(lower_bound(coords.begin(), coords.end(), rightEnd[i]) - coords.begin());
        mcmf.addEdge(u, v, 1, -(rightEnd[i] - leftEnd[i]));
    }

    pair<int, long long> result = mcmf.run(source, sink, k);
    cout << -result.second << '\n';

    return 0;
}
