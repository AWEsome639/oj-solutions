#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int c;
    scanf("%d", &c);
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    vector<ll> v(k + 1, 0), w(k + 2, 0);
    for (int i = 1; i < k; ++i) scanf("%lld", &v[i]);
    for (int i = 2; i <= k; ++i) scanf("%lld", &w[i]);

    vector<vector<pair<int, ll>>> road(n + 1);
    vector<int> dx(n + 1);

    unordered_map<long long, int> id;
    vector<pair<int, int>> stateOf;
    vector<vector<pair<int, ll>>> adj;

    auto getId = [&](int x, int p) -> int {
        long long kk = (long long)x * (k + 1) + p;
        auto it = id.find(kk);
        if (it != id.end()) return it->second;
        int s = (int)stateOf.size();
        id[kk] = s;
        stateOf.push_back({x, p});
        adj.push_back({});
        return s;
    };

    for (int x = 1; x <= n; ++x) {
        int d;
        scanf("%d", &d);
        dx[x] = d;
        for (int j = 1; j <= d; ++j) {
            int y; ll z;
            scanf("%d %lld", &y, &z);
            road[x].push_back({y, z});
            getId(x, j);
            getId(y, j);
        }
    }

    for (int x = 1; x <= n; ++x) {
        for (int p = 1; p < dx[x]; ++p) {
            int a = getId(x, p), b = getId(x, p + 1);
            adj[a].push_back({b, v[p]});
            adj[b].push_back({a, w[p + 1]});
        }
    }

    for (int x = 1; x <= n; ++x) {
        for (int j = 0; j < dx[x]; ++j) {
            int y = road[x][j].first;
            ll z = road[x][j].second;
            int a = getId(x, j + 1), b = getId(y, j + 1);
            adj[a].push_back({b, z});
        }
    }

    int S = (int)stateOf.size();
    const ll INF = LLONG_MAX / 4;
    vector<ll> dist(S, INF);
    int s = getId(1, 1);
    dist[s] = 0;
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    pq.push({0, s});

    while (!pq.empty()) {
        pair<ll, int> top = pq.top(); pq.pop();
        ll d = top.first; int u = top.second;
        if (d != dist[u]) continue;
        for (size_t e = 0; e < adj[u].size(); ++e) {
            int to = adj[u][e].first;
            ll cost = adj[u][e].second;
            if (dist[to] > d + cost) {
                dist[to] = d + cost;
                pq.push({dist[to], to});
            }
        }
    }

    vector<ll> ans(n + 1, INF);
    for (int i = 0; i < S; ++i) {
        int x = stateOf[i].first;
        if (dist[i] < ans[x]) ans[x] = dist[i];
    }
    for (int x = 1; x <= n; ++x) {
        if (ans[x] >= INF) printf("-1");
        else printf("%lld", ans[x]);
        printf(x == n ? "\n" : " ");
    }
    return 0;
}
// Time: O((n+m) log(n+m)), Memory: O(n+m)
