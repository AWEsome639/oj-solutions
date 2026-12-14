#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e15;

struct MCMF {
    struct Edge { int to, rev; long long cap, cost; };
    vector<vector<Edge>> g;
    vector<long long> dis, pot;
    vector<int> prevv, preve;
    int n;
    MCMF(int n) : g(n), dis(n), pot(n), prevv(n), preve(n), n(n) {}
    void addEdge(int a, int b, long long cap, long long cost) {
        g[a].push_back({b, (int)g[b].size(), cap, cost});
        g[b].push_back({a, (int)g[a].size() - 1, 0, -cost});
    }
    bool spfa(int s, int t) {
        fill(dis.begin(), dis.end(), INF);
        vector<bool> inq(n, false);
        queue<int> q;
        dis[s] = 0; q.push(s); inq[s] = true;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = false;
            for (int i = 0; i < (int)g[u].size(); ++i) {
                Edge &e = g[u][i];
                if (e.cap > 0 && dis[e.to] > dis[u] + e.cost) {
                    dis[e.to] = dis[u] + e.cost;
                    prevv[e.to] = u; preve[e.to] = i;
                    if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
                }
            }
        }
        return dis[t] < INF;
    }
    long long minCost(int s, int t, long long maxf) {
        long long flow = 0, cost = 0;
        while (maxf > 0 && spfa(s, t)) {
            long long f = maxf;
            for (int v = t; v != s; v = prevv[v])
                f = min(f, g[prevv[v]][preve[v]].cap);
            maxf -= f; flow += f;
            for (int v = t; v != s; v = prevv[v]) {
                Edge &e = g[prevv[v]][preve[v]];
                e.cap -= f;
                g[v][e.rev].cap += f;
                cost += f * e.cost;
            }
        }
        return cost;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<tuple<int,int,int>> orig;
    vector<int> outdeg(N + 1, 0);
    long long baseline = 0;
    for (int i = 1; i <= N; ++i) {
        int k; cin >> k;
        outdeg[i] = k;
        for (int j = 0; j < k; ++j) {
            int b, t; cin >> b >> t;
            orig.emplace_back(i, b, t);
            baseline += t;
        }
    }
    int S = N + 1, T = N + 2, SS = N + 3, TT = N + 4;
    MCMF mcmf(TT + 1);
    mcmf.addEdge(S, 1, INF, 0);
    for (int i = 1; i <= N; ++i)
        mcmf.addEdge(i, T, INF, 0);   // a session may end at ANY node (statement: may quit at any time)
    mcmf.addEdge(T, S, INF, 0);

    vector<long long> bal(N + 1, 0);
    for (auto &e : orig) {
        int u = get<0>(e), v = get<1>(e), t = get<2>(e);
        mcmf.addEdge(u, v, INF, t);
        bal[u] -= 1; bal[v] += 1;
    }
    long long supply = 0;
    for (int i = 1; i <= N; ++i) {
        if (bal[i] > 0) { mcmf.addEdge(SS, i, bal[i], 0); supply += bal[i]; }
        else if (bal[i] < 0) mcmf.addEdge(i, TT, -bal[i], 0);
    }
    long long extra = mcmf.minCost(SS, TT, supply);
    cout << baseline + extra << '\n';
    return 0;
}
// Time: O(F E V), Memory: O(E+V)
