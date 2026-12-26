#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll INF = (1LL << 62);

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int i = 0; i < n - 1; i++) {
        int x, y; scanf("%d %d", &x, &y);
    }
    vector<vector<pair<int, ll> > > adj(n);
    for (int i = 0; i < m; i++) {
        int u, v; ll c;
        scanf("%d %d %lld", &u, &v, &c);
        --u; --v;
        if (u == v) continue;
        adj[u].push_back(make_pair(v, c));
        adj[v].push_back(make_pair(u, c));
    }
    vector<int> term(k);
    for (int i = 0; i < k; i++) { scanf("%d", &term[i]); --term[i]; }
    int S = 1 << k;
    vector<ll> dp((size_t)S * n, INF);
    for (int i = 0; i < k; i++) dp[(size_t)(1 << i) * n + term[i]] = 0;
    typedef pair<ll, int> pli;
    for (int mask = 1; mask < S; mask++) {
        ll* cur = &dp[(size_t)mask * n];
        if ((mask & (mask - 1)) != 0) {
            for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
                int other = mask ^ sub;
                if (other == 0 || sub > other) continue;
                const ll* A = &dp[(size_t)sub * n];
                const ll* B = &dp[(size_t)other * n];
                for (int v = 0; v < n; v++) {
                    if (A[v] == INF || B[v] == INF) continue;
                    ll cand = A[v] + B[v];
                    if (cand < cur[v]) cur[v] = cand;
                }
            }
        }
        priority_queue<pli, vector<pli>, greater<pli> > pq;
        for (int v = 0; v < n; v++) if (cur[v] < INF) pq.push(make_pair(cur[v], v));
        while (!pq.empty()) {
            pli top = pq.top(); pq.pop();
            ll d = top.first; int u = top.second;
            if (d != cur[u]) continue;
            for (size_t ei = 0; ei < adj[u].size(); ei++) {
                int v = adj[u][ei].first; ll w = adj[u][ei].second;
                ll nd = d + w;
                if (nd < cur[v]) { cur[v] = nd; pq.push(make_pair(nd, v)); }
            }
        }
    }
    ll ans = INF;
    const ll* full = &dp[(size_t)(S - 1) * n];
    for (int v = 0; v < n; v++) if (full[v] < ans) ans = full[v];
    if (ans >= INF / 2) printf("-1\n");
    else printf("%lld\n", ans);
    return 0;
}
