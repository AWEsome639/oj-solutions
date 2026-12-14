#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)3e18;

int N, M;
int S, T;
ll L, K;
vector<vector<pair<int, ll>>> g;

vector<ll> dijkstra(int src) {
    vector<ll> d(N + 1, INF);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    d[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto cur = pq.top(); pq.pop();
        int u = cur.second;
        if (cur.first > d[u]) continue;
        for (auto e : g[u]) {
            int v = e.first; ll w = e.second;
            if (d[u] == INF) continue;
            if (d[v] > d[u] + w) {
                d[v] = d[u] + w;
                pq.push({d[v], v});
            }
        }
    }
    return d;
}

struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n) : n(n), bit(n + 2, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) bit[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
};

int main() {
    scanf("%d %d", &N, &M);
    scanf("%d %d %lld %lld", &S, &T, &L, &K);
    g.assign(N + 1, {});
    for (int i = 0; i < M; i++) {
        int u, v; ll c;
        scanf("%d %d %lld", &u, &v, &c);
        g[u].push_back({v, c});
        g[v].push_back({u, c});
    }
    vector<ll> ds = dijkstra(S);
    vector<ll> dt = dijkstra(T);

    if (ds[T] <= K) {
        ll ans = (ll)N * (N - 1) / 2;
        printf("%lld\n", ans);
        return 0;
    }

    ll W = K - L;

    // P: ordered incidences ds[u]+dt[v] <= W, exclude self
    vector<ll> E = dt;
    sort(E.begin(), E.end());
    ll P = 0;
    int selfBoth = 0;
    for (int u = 1; u <= N; u++) {
        ll thr = W - ds[u];
        int cnt = upper_bound(E.begin(), E.end(), thr) - E.begin();
        P += cnt;
        if (ds[u] + dt[u] <= W) selfBoth++;
    }
    P -= selfBoth;

    // M: both-valid relation count (symmetric), incl self
    vector<int> ord(N);
    for (int i = 0; i < N; i++) ord[i] = i + 1;
    sort(ord.begin(), ord.end(), [&](int a, int b) { return ds[a] < ds[b]; });

    vector<ll> vals;
    for (int u = 1; u <= N; u++) vals.push_back(dt[u]);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int D = vals.size();
    Fenwick bit(D);

    vector<int> ev(N);
    for (int i = 0; i < N; i++) ev[i] = i + 1;
    sort(ev.begin(), ev.end(), [&](int a, int b) { return W - dt[a] < W - dt[b]; });

    ll Mrel = 0;
    int p = 0;
    for (int id : ev) {
        ll thr = W - dt[id];
        while (p < N && ds[ord[p]] <= thr) {
            int pos = lower_bound(vals.begin(), vals.end(), dt[ord[p]]) - vals.begin() + 1;
            bit.add(pos, 1);
            p++;
        }
        ll t2 = W - ds[id];
        int pos2 = upper_bound(vals.begin(), vals.end(), t2) - vals.begin();
        Mrel += bit.sum(pos2);
    }
    ll Q = (Mrel - selfBoth) / 2;
    ll ans = P - Q;
    printf("%lld\n", ans);
    return 0;
}
// Time: O((N+M) log N), Memory: O(N)
