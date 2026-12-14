#include <bits/stdc++.h>
using namespace std;

long long gcdll(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

struct Frac {
    long long p, q;
    Frac(long long p_ = 0, long long q_ = 1) : p(p_), q(q_) { norm(); }
    void norm() {
        if (q < 0) { p = -p; q = -q; }
        if (p == 0) { q = 1; return; }
        long long g = gcdll(p < 0 ? -p : p, q);
        if (g > 0) { p /= g; q /= g; }
    }
    Frac operator+(const Frac& o) const {
        long long np = p * o.q + o.p * q;
        long long nq = q * o.q;
        return Frac(np, nq);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n + 1);
    vector<int> deg(n + 1, 0), indeg(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> deg[i];
        for (int j = 0; j < deg[i]; j++) {
            int v; cin >> v;
            g[i].push_back(v);
            indeg[v]++;
        }
    }
    vector<Frac> flow(n + 1);
    for (int i = 1; i <= m; i++) flow[i] = Frac(1, 1);
    queue<int> q;
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (deg[u] == 0) continue;
        Frac share(flow[u].p, flow[u].q * deg[u]);
        for (int v : g[u]) {
            flow[v] = flow[v] + share;
            if (--indeg[v] == 0) q.push(v);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] == 0) {
            cout << flow[i].p << " " << flow[i].q << "\n";
        }
    }
    return 0;
}
// Time: O(n + edges), Memory: O(n + edges)
