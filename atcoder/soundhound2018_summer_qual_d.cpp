#include <bits/stdc++.h>
using namespace std;
static const long long INF = (long long)4e18;
int n, m;
vector<int> eu, ev;
vector<long long> ea, eb;
vector<vector<int> > adj;
vector<long long> dijk(int s, const vector<long long>& w) {
    vector<long long> d(n, INF);
    typedef pair<long long, int> P;
    priority_queue<P, vector<P>, greater<P> > pq;
    d[s] = 0;
    pq.push(P(0, s));
    while (!pq.empty()) {
        P top = pq.top(); pq.pop();
        long long dd = top.first;
        int v = top.second;
        if (dd != d[v]) continue;
        for (size_t k = 0; k < adj[v].size(); k++) {
            int e = adj[v][k];
            int to = eu[e] ^ ev[e] ^ v;
            long long nd = dd + w[e];
            if (nd < d[to]) { d[to] = nd; pq.push(P(nd, to)); }
        }
    }
    return d;
}
int main() {
    int s, t;
    if (scanf("%d %d %d %d", &n, &m, &s, &t) != 4) return 1;
    s--; t--;
    eu.assign(m, 0); ev.assign(m, 0); ea.assign(m, 0); eb.assign(m, 0);
    adj.assign(n, vector<int>());
    for (int i = 0; i < m; i++) {
        int u, v;
        long long a, b;
        scanf("%d %d %lld %lld", &u, &v, &a, &b);
        u--; v--;
        eu[i] = u; ev[i] = v; ea[i] = a; eb[i] = b;
        adj[u].push_back(i);
        adj[v].push_back(i);
    }
    vector<long long> dy = dijk(s, ea);
    vector<long long> ds = dijk(t, eb);
    vector<long long> best(n + 1, INF);
    for (int v = n - 1; v >= 0; v--) {
        best[v] = best[v + 1];
        if (dy[v] < INF && ds[v] < INF) best[v] = min(best[v], dy[v] + ds[v]);
    }
    const long long START = 1000000000000000LL;
    for (int i = 0; i < n; i++) {
        // 第 i 年（0-indexed）：可用兑换城市 v >= i+1（1-indexed） => 0-indexed v >= i
        printf("%lld\n", START - best[i]);
    }
    return 0;
}
