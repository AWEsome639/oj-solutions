#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// LOJ 6533: pick a simple path between two key points with edge-weight sum w;
// score = E[k-th smallest of w iid U[0,1]] = k/(w+1).  So minimise w (shortest
// path between two different key points), then print k * inverse(w+1) mod P.
//
// P = 31525197391593473 ~ 3.15e16, so a*b needs 128-bit headroom; this machine
// is Apple clang without __int128 guaranteed, so multiply with shift-add.
static const ll MOD = 31525197391593473LL;

static ll mulmod(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    ll r = 0;
    a %= MOD;
    while (b) {
        if (b & 1) { r += a; if (r >= MOD) r -= MOD; }
        a += a; if (a >= MOD) a -= MOD;
        b >>= 1;
    }
    return r;
}
static ll pw(ll a, ll e) {
    ll r = 1 % MOD;
    while (e) { if (e & 1) r = mulmod(r, a); a = mulmod(a, a); e >>= 1; }
    return r;
}

int main() {
    int n, m; ll k0;
    if (scanf("%d %d %lld", &n, &m, &k0) != 3) return 0;
    vector<vector<pair<int, ll> > > g(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v; ll c;
        scanf("%d %d %lld", &u, &v, &c);
        g[u].push_back(make_pair(v, c));
        g[v].push_back(make_pair(u, c));
    }
    int z;
    scanf("%d", &z);
    vector<ll> dist(n + 1, LLONG_MAX);
    vector<int> src(n + 1, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    for (int i = 0; i < z; i++) {
        int x;
        scanf("%d", &x);
        dist[x] = 0; src[x] = x;
        pq.push(make_pair(0LL, x));
    }
    while (!pq.empty()) {
        int u = pq.top().second; ll du = pq.top().first; pq.pop();
        if (du != dist[u]) continue;
        for (size_t i = 0; i < g[u].size(); i++) {
            int v = g[u][i].first; ll w = g[u][i].second;
            if (dist[v] > du + w) {
                dist[v] = du + w;
                src[v] = src[u];
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    ll ans = LLONG_MAX;
    for (int u = 1; u <= n; u++)
        if (src[u] != -1)
            for (size_t i = 0; i < g[u].size(); i++) {
                int v = g[u][i].first; ll w = g[u][i].second;
                if (src[v] != -1 && src[u] != src[v] && dist[u] + w + dist[v] < ans)
                    ans = dist[u] + w + dist[v];
            }
    if (ans == LLONG_MAX) { printf("0\n"); return 0; }
    printf("%lld\n", mulmod(k0 % MOD, pw(ans + 1, MOD - 2)));
    return 0;
}
// Time: O((n+m) log n + log MOD), Memory: O(n+m)
