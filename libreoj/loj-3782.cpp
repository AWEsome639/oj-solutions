#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, cap, rev;
    long long cost;
};

vector<vector<Edge>> g;

void addEdge(int u, int v, int cap, long long cost) {
    g[u].push_back({v, cap, (int)g[v].size(), cost});
    g[v].push_back({u, 0, (int)g[u].size() - 1, -cost});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<int> C(n + 1);
    long long demand = 0;
    for (int j = 1; j <= n; ++j) {
        cin >> C[j];
        demand += C[j];
    }

    vector<vector<int>> A(m + 1, vector<int>(n + 1));
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> A[i][j];

    int S = 0;
    int empBase = 1;
    int prodBase = 1 + m;
    int T = 1 + m + n;
    int V = T + 1;
    g.assign(V, vector<Edge>());

    const int INF = 1e9;

    for (int i = 1; i <= m; ++i) {
        int Si;
        cin >> Si;
        vector<int> Tbound(Si + 1, 0);
        for (int k = 1; k <= Si; ++k) cin >> Tbound[k];
        vector<long long> W(Si + 2);
        for (int k = 1; k <= Si + 1; ++k) cin >> W[k];

        for (int k = 1; k <= Si; ++k) {
            int cap = Tbound[k] - Tbound[k - 1];
            addEdge(S, empBase + i - 1, cap, W[k]);
        }
        addEdge(S, empBase + i - 1, INF, W[Si + 1]);

        for (int j = 1; j <= n; ++j) {
            if (A[i][j]) {
                addEdge(empBase + i - 1, prodBase + j - 1, INF, 0LL);
            }
        }
    }

    for (int j = 1; j <= n; ++j) {
        addEdge(prodBase + j - 1, T, C[j], 0LL);
    }

    // Min-cost max-flow with Dijkstra and potentials
    vector<long long> h(V, 0), dist(V);
    vector<int> prevv(V), preve(V);
    long long flow = 0, cost = 0;

    while (flow < demand) {
        priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                       greater<pair<long long, int>>> pq;
        fill(dist.begin(), dist.end(), (long long)1e18);
        dist[S] = 0;
        pq.push({0, S});
        while (!pq.empty()) {
            long long d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (dist[u] < d) continue;
            for (int e = 0; e < (int)g[u].size(); ++e) {
                Edge &ed = g[u][e];
                if (ed.cap > 0 && dist[ed.to] > d + ed.cost + h[u] - h[ed.to]) {
                    dist[ed.to] = d + ed.cost + h[u] - h[ed.to];
                    prevv[ed.to] = u;
                    preve[ed.to] = e;
                    pq.push({dist[ed.to], ed.to});
                }
            }
        }
        if (dist[T] == (long long)1e18) break;

        for (int v = 0; v < V; ++v)
            if (dist[v] < (long long)1e18) h[v] += dist[v];

        long long aug = demand - flow;
        for (int v = T; v != S; v = prevv[v]) {
            aug = min(aug, (long long)g[prevv[v]][preve[v]].cap);
        }
        flow += aug;
        cost += aug * h[T];
        for (int v = T; v != S; v = prevv[v]) {
            Edge &ed = g[prevv[v]][preve[v]];
            ed.cap -= (int)aug;
            g[v][ed.rev].cap += (int)aug;
        }
    }

    cout << cost << '\n';
    return 0;
}
// Time: O(F E log V), Memory: O(V + E)
