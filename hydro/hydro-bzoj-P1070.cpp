#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct MCMF {
    struct Edge { int to, rev; int cap; ll cost; };
    int n;
    vector<vector<Edge>> g;
    MCMF(int n) : n(n), g(n) {}
    void addEdge(int u, int v, int cap, ll cost) {
        Edge a{v, (int)g[v].size(), cap, cost};
        Edge b{u, (int)g[u].size(), 0, -cost};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    pair<int,ll> minCostFlow(int s, int t, int maxf) {
        const ll INF = (ll)4e18;
        int flow = 0; ll cost = 0;
        vector<ll> dist(n);
        vector<int> pv(n), pe(n);
        vector<char> inq(n);
        while (flow < maxf) {
            fill(dist.begin(), dist.end(), INF);
            fill(inq.begin(), inq.end(), 0);
            queue<int> q;
            dist[s] = 0; q.push(s); inq[s] = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop(); inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u; pe[e.to] = i;
                        if (!inq[e.to]) { inq[e.to] = 1; q.push(e.to); }
                    }
                }
            }
            if (dist[t] >= INF) break;
            int add = maxf - flow;
            for (int v = t; v != s; v = pv[v]) add = min(add, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= add;
                g[v][e.rev].cap += add;
            }
            flow += add;
            cost += dist[t] * add;
        }
        return {flow, cost};
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M, N;
    if (!(cin >> M >> N)) return 0;
    vector<vector<int>> T(N + 1, vector<int>(M + 1));
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= M; j++) cin >> T[i][j];
    int S = 0;
    int carBase = 1;
    int slotBase = 1 + N;
    int sink = slotBase + M * N;
    MCMF mf(sink + 1);
    for (int i = 1; i <= N; i++) {
        mf.addEdge(S, carBase + i - 1, 1, 0);
        for (int j = 0; j < M; j++) {
            for (int s = 1; s <= N; s++) {
                int slot = slotBase + j * N + (s - 1);
                mf.addEdge(carBase + i - 1, slot, 1, (ll)s * T[i][j + 1]);
            }
        }
    }
    for (int j = 0; j < M; j++)
        for (int s = 1; s <= N; s++)
            mf.addEdge(slotBase + j * N + (s - 1), sink, 1, 0);
    auto res = mf.minCostFlow(S, sink, N);
    double avg = (double)res.second / N;
    cout << fixed << setprecision(2) << avg << "\n";
    return 0;
}
