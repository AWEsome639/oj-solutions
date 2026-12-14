#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, p;
    cin >> n >> m >> p;
    vector<vector<Edge>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v; long long w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    map<int, vector<int>> byChannel;
    for (int i = 0; i < p; ++i) {
        int c, d;
        cin >> c >> d;
        byChannel[c].push_back(d);
    }

    vector<int> term;
    vector<int> channelOf;
    int cid = 0;
    for (auto &kv : byChannel) {
        for (int v : kv.second) {
            term.push_back(v);
            channelOf.push_back(cid);
        }
        ++cid;
    }
    int P = (int)term.size();
    int C = cid;

    vector<int> chMask(C, 0);
    for (int i = 0; i < P; ++i) chMask[channelOf[i]] |= 1 << i;

    int full = 1 << P;
    const long long INF = LLONG_MAX / 4;
    vector<vector<long long>> f(full, vector<long long>(n + 1, INF));

    for (int i = 0; i < P; ++i) {
        f[1 << i][term[i]] = 0;
    }

    for (int mask = 1; mask < full; ++mask) {
        for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
            int other = mask ^ sub;
            if (sub > other) continue;
            for (int v = 1; v <= n; ++v) {
                if (f[sub][v] < INF && f[other][v] < INF) {
                    f[mask][v] = min(f[mask][v], f[sub][v] + f[other][v]);
                }
            }
        }
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<int,int>>> pq;
        for (int v = 1; v <= n; ++v) {
            if (f[mask][v] < INF) pq.push({f[mask][v], v});
        }
        while (!pq.empty()) {
            long long d = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            if (d != f[mask][u]) continue;
            for (auto &e : g[u]) {
                if (f[mask][e.to] > d + e.w) {
                    f[mask][e.to] = d + e.w;
                    pq.push({f[mask][e.to], e.to});
                }
            }
        }
    }

    // bestT[channel subset mask] = min Steiner tree over its terminals
    int cfull = 1 << C;
    vector<long long> bestT(cfull, INF);
    for (int cs = 1; cs < cfull; ++cs) {
        int tm = 0;
        for (int c = 0; c < C; ++c) if (cs >> c & 1) tm |= chMask[c];
        for (int v = 1; v <= n; ++v) bestT[cs] = min(bestT[cs], f[tm][v]);
    }

    vector<long long> H(cfull, INF);
    H[0] = 0;
    for (int cs = 1; cs < cfull; ++cs) {
        for (int sub = cs; sub; sub = (sub - 1) & cs) {
            if (bestT[sub] < INF && H[cs ^ sub] < INF) {
                H[cs] = min(H[cs], bestT[sub] + H[cs ^ sub]);
            }
        }
    }

    cout << H[cfull - 1] << '\n';
    return 0;
}
// Time: O(3^P * n + 2^P * m log n), Memory: O(2^P * n)
