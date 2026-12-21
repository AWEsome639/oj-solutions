#include <bits/stdc++.h>
using namespace std;

struct MinCostMaxFlow {
    struct Edge {
        int to, cap, cost, next;
    };
    vector<int> head;
    vector<Edge> edges;
    int n;
    MinCostMaxFlow(int n_) : head(n_, -1), n(n_) {}
    void addEdge(int u, int v, int cap, int cost) {
        edges.push_back({v, cap, cost, head[u]});
        head[u] = (int)edges.size() - 1;
        edges.push_back({u, 0, -cost, head[v]});
        head[v] = (int)edges.size() - 1;
    }
    pair<int, long long> run(int s, int t) {
        int flow = 0;
        long long cost = 0;
        const long long INF = (1LL << 60);
        vector<long long> dist(n);
        vector<int> inq(n), preEdge(n), preNode(n);
        while (true) {
            fill(dist.begin(), dist.end(), INF);
            fill(inq.begin(), inq.end(), 0);
            dist[s] = 0;
            queue<int> q;
            q.push(s);
            inq[s] = 1;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                inq[u] = 0;
                for (int e = head[u]; e != -1; e = edges[e].next) {
                    if (edges[e].cap <= 0) continue;
                    int v = edges[e].to;
                    if (dist[v] > dist[u] + edges[e].cost) {
                        dist[v] = dist[u] + edges[e].cost;
                        preEdge[v] = e;
                        preNode[v] = u;
                        if (!inq[v]) {
                            inq[v] = 1;
                            q.push(v);
                        }
                    }
                }
            }
            if (dist[t] == INF) break;
            int add = INT_MAX;
            for (int v = t; v != s; v = preNode[v]) {
                add = min(add, edges[preEdge[v]].cap);
            }
            flow += add;
            cost += 1LL * add * dist[t];
            for (int v = t; v != s; v = preNode[v]) {
                edges[preEdge[v]].cap -= add;
                edges[preEdge[v] ^ 1].cap += add;
            }
        }
        return {flow, cost};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> V(N);
    for (int i = 0; i < N; ++i) cin >> V[i];

    int S = 2 * N, T = 2 * N + 1, SS = 2 * N + 2, TT = 2 * N + 3;
    MinCostMaxFlow mf(2 * N + 4);
    vector<long long> bal(2 * N + 4, 0);
    long long base = 0;

    auto addLower = [&](int u, int v, int low, int up, int c) {
        base += 1LL * low * c;
        bal[u] -= low;
        bal[v] += low;
        if (up > low) mf.addEdge(u, v, up - low, c);
    };

    for (int i = 0; i < N; ++i) {
        int in = i, out = N + i;
        mf.addEdge(S, in, M, 0);
        mf.addEdge(out, T, M, 0);
        addLower(in, out, V[i], V[i], 0);
    }

    for (int i = 0; i < N - 1; ++i) {
        for (int j = i + 1; j < N; ++j) {
            int w;
            cin >> w;
            if (w != -1) mf.addEdge(N + i, j, M, w);
        }
    }

    mf.addEdge(T, S, M, 0);

    long long need = 0;
    for (int i = 0; i < 2 * N + 2; ++i) {
        if (bal[i] > 0) {
            mf.addEdge(SS, i, (int)bal[i], 0);
            need += bal[i];
        } else if (bal[i] < 0) {
            mf.addEdge(i, TT, (int)(-bal[i]), 0);
        }
    }

    pair<int, long long> res = mf.run(SS, TT);
    if (res.first < need) {
        cout << -1 << "\n";
    } else {
        cout << base + res.second << "\n";
    }
    return 0;
}
