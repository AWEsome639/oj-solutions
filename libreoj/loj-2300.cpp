#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, cap, rev;
    double cost;
};

vector<vector<Edge>> g;

void addEdge(int u, int v, int cap, double cost) {
    g[u].push_back({v, cap, (int)g[v].size(), cost});
    g[v].push_back({u, 0, (int)g[u].size() - 1, -cost});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<double> AS(N + 1);
    vector<int> AM(N + 1);
    for (int i = 1; i <= N; ++i) cin >> AS[i];
    for (int i = 1; i <= N; ++i) cin >> AM[i];

    vector<int> german(N + 1);
    for (int i = 1; i <= N; ++i) cin >> german[i];

    int S = 0, T = N + 1, V = N + 2;
    g.assign(V, vector<Edge>());

    for (int i = 1; i <= N; ++i) {
        if (AM[i] > 0 && AS[i] > 0.0) {
            addEdge(S, i, AM[i], -log(AS[i]));
        }
        if (german[i]) {
            addEdge(i, T, K, 0.0);
        }
    }

    int i, j;
    double s;
    int m;
    while (cin >> i >> j) {
        if (i == -1 && j == -1) break;
        cin >> s >> m;
        if (s > 0.0 && m > 0) {
            double c = -log(s);
            addEdge(i, j, m, c);
            addEdge(j, i, m, c);
        }
    }

    // Min-cost max-flow (Dijkstra with potentials)
    vector<double> h(V, 0.0), dist(V);
    vector<int> prevv(V), preve(V);
    int flow = 0;
    double totalCost = 0.0;

    while (flow < K) {
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
        fill(dist.begin(), dist.end(), 1e100);
        dist[S] = 0.0;
        pq.push({0.0, S});
        while (!pq.empty()) {
            double d = pq.top().first;
            int v = pq.top().second;
            pq.pop();
            if (dist[v] < d) continue;
            for (int e = 0; e < (int)g[v].size(); ++e) {
                Edge &ed = g[v][e];
                if (ed.cap > 0 && dist[ed.to] > d + ed.cost + h[v] - h[ed.to]) {
                    dist[ed.to] = d + ed.cost + h[v] - h[ed.to];
                    prevv[ed.to] = v;
                    preve[ed.to] = e;
                    pq.push({dist[ed.to], ed.to});
                }
            }
        }
        if (dist[T] > 1e90) break;
        for (int v = 0; v < V; ++v) if (dist[v] < 1e90) h[v] += dist[v];
        int add = K - flow;
        for (int v = T; v != S; v = prevv[v]) {
            add = min(add, g[prevv[v]][preve[v]].cap);
        }
        flow += add;
        totalCost += add * h[T];
        for (int v = T; v != S; v = prevv[v]) {
            Edge &ed = g[prevv[v]][preve[v]];
            ed.cap -= add;
            g[v][ed.rev].cap += add;
        }
    }

    double P;
    if (flow < K) {
        P = 0.0;
    } else {
        P = exp(-totalCost);
    }
    printf("%.5g\n", P);
    return 0;
}
// Time: O(K * (E log V)), Memory: O(V + E)
