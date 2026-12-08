// LOJ 2096 「CQOI2015」网络吞吐量
// 只在最短路 DAG 上转发（dist1[u] + w + distn[v] == dist1[n]），
// 每个路由器拆点限流（吞吐量），求 1 -> n 最大流。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <queue>
#include <vector>
using namespace std;
typedef long long ll;
static const ll INF = (ll)1e18;

int n, m;
static int eu[100005], ev[100005];
static ll ew[100005];
static ll cap[505];
static ll d1[505], dn[505];

// ---- Dijkstra on adjacency built as CSR ----
static int head[505], nxt[200005], to[200005];
static ll wt[200005];
static int ecnt = 0;
static inline void addEdge(int u, int v, ll w) {
    to[ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

static void dijkstra(int src, ll *dist) {
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;
    priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
    pq.push(make_pair(0LL, src));
    while (!pq.empty()) {
        pair<ll, int> pr = pq.top(); pq.pop();
        int u = pr.second;
        if (pr.first != dist[u]) continue;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            ll nd = pr.first + wt[e];
            if (nd < dist[v]) { dist[v] = nd; pq.push(make_pair(nd, v)); }
        }
    }
}

// ---- Dinic ----
static const int MAXV = 1010;
static int ghead[MAXV], gnxt[400005], gto[400005], gcur[MAXV], glv[MAXV];
static ll gcap[400005];
static int gcnt = 0;
static inline void gadd(int u, int v, ll c) {
    gto[gcnt] = v; gcap[gcnt] = c; gnxt[gcnt] = ghead[u]; ghead[u] = gcnt++;
    gto[gcnt] = u; gcap[gcnt] = 0; gnxt[gcnt] = ghead[v]; ghead[v] = gcnt++;
}
static bool bfs(int s, int t) {
    memset(glv, -1, sizeof(glv));
    queue<int> q; q.push(s); glv[s] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = ghead[u]; e != -1; e = gnxt[e])
            if (gcap[e] > 0 && glv[gto[e]] < 0) { glv[gto[e]] = glv[u] + 1; q.push(gto[e]); }
    }
    return glv[t] >= 0;
}
static ll dfs(int u, int t, ll f) {
    if (u == t) return f;
    for (int &e = gcur[u]; e != -1; e = gnxt[e]) {
        int v = gto[e];
        if (gcap[e] > 0 && glv[v] == glv[u] + 1) {
            ll ret = dfs(v, t, f < gcap[e] ? f : gcap[e]);
            if (ret > 0) { gcap[e] -= ret; gcap[e ^ 1] += ret; return ret; }
        }
    }
    return 0;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    memset(head, -1, sizeof(head));
    for (int i = 0; i < m; i++) {
        scanf("%d %d %lld", &eu[i], &ev[i], &ew[i]);
        eu[i]--; ev[i]--;
        addEdge(eu[i], ev[i], ew[i]);
        addEdge(ev[i], eu[i], ew[i]);
    }
    for (int i = 0; i < n; i++) scanf("%lld", &cap[i]);
    dijkstra(0, d1);
    dijkstra(n - 1, dn);
    ll D = d1[n - 1];
    if (D >= INF) { printf("0\n"); return 0; }

    memset(ghead, -1, sizeof(ghead));
    // node i: in = 2i, out = 2i+1
    for (int i = 0; i < n; i++) {
        ll c = (i == 0 || i == n - 1) ? INF : cap[i];
        gadd(2 * i, 2 * i + 1, c);
    }
    for (int i = 0; i < m; i++) {
        int a = eu[i], b = ev[i];
        if (d1[a] < INF && dn[b] < INF && d1[a] + ew[i] + dn[b] == D) gadd(2 * a + 1, 2 * b, INF);
        if (d1[b] < INF && dn[a] < INF && d1[b] + ew[i] + dn[a] == D) gadd(2 * b + 1, 2 * a, INF);
    }
    int S = 2 * 0, T = 2 * (n - 1) + 1;
    ll flow = 0;
    while (bfs(S, T)) {
        for (int i = 0; i < 2 * n; i++) gcur[i] = ghead[i];
        ll f;
        while ((f = dfs(S, T, INF)) > 0) flow += f;
    }
    printf("%lld\n", flow);
    return 0;
}
