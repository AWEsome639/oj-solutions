#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

int N, M, L;
struct Edge { int a, b; ll c; };
vector<Edge> edges;
vector<vector<pair<int,ll>>> g, gr;

vector<ll> dijkstra(int s, const vector<vector<pair<int,ll>>> &adj, vector<int> &par) {
    vector<ll> d(N + 1, INF);
    par.assign(N + 1, 0);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        ll du = pq.top().first; int u = pq.top().second; pq.pop();
        if (du != d[u]) continue;
        for (size_t t = 0; t < adj[u].size(); t++) {
            int v = adj[u][t].first; ll w = adj[u][t].second;
            if (d[v] > d[u] + w) {
                d[v] = d[u] + w;
                par[v] = u;
                pq.push({d[v], v});
            }
        }
    }
    return d;
}

vector<ll> seg;
void chmin(int node, int l, int r, int ql, int qr, ll val) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) { seg[node] = min(seg[node], val); return; }
    int mid = (l + r) / 2;
    chmin(node*2, l, mid, ql, qr, val);
    chmin(node*2+1, mid+1, r, ql, qr, val);
}
ll query(int node, int l, int r, int pos) {
    ll res = seg[node];
    if (l == r) return res;
    int mid = (l + r) / 2;
    if (pos <= mid) res = min(res, query(node*2, l, mid, pos));
    else res = min(res, query(node*2+1, mid+1, r, pos));
    return res;
}

int main() {
    scanf("%d %d %d", &N, &M, &L);
    edges.resize(M + 1);
    g.resize(N + 1); gr.resize(N + 1);
    for (int i = 1; i <= M; i++) {
        int a, b; ll c;
        scanf("%d %d %lld", &a, &b, &c);
        edges[i] = {a, b, c};
        g[a].push_back({b, c});
        gr[b].push_back({a, c});
    }
    vector<int> sp(L);
    for (int i = 0; i < L; i++) scanf("%d", &sp[i]);

    vector<int> pathv;
    vector<bool> onEdge(M + 1, false);
    int cur = 1;
    pathv.push_back(1);
    for (int i = 0; i < L; i++) {
        onEdge[sp[i]] = true;
        pathv.push_back(edges[sp[i]].b);
        cur = edges[sp[i]].b;
    }

    vector<int> rankv(N + 1, -1);
    for (int i = 0; i <= L; i++) rankv[pathv[i]] = i;

    vector<int> parF, parR;
    vector<ll> d1 = dijkstra(1, g, parF);
    vector<ll> dn = dijkstra(N, gr, parR);

    vector<int> out(N + 1, 0), in(N + 1, L);
    // forward shortest-path tree: divergence rank
    {
        vector<vector<int>> ch(N + 1);
        for (int v = 2; v <= N; v++) if (parF[v]) ch[parF[v]].push_back(v);
        queue<int> q; q.push(1);
        out[1] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : ch[u]) {
                out[v] = rankv[v] >= 0 ? rankv[v] : out[u];
                q.push(v);
            }
        }
    }
    // reverse shortest-path tree: rejoin rank
    {
        vector<vector<int>> ch(N + 1);
        for (int v = 1; v < N; v++) if (parR[v]) ch[parR[v]].push_back(v);
        queue<int> q; q.push(N);
        in[N] = L;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : ch[u]) {
                in[v] = rankv[v] >= 0 ? rankv[v] : in[u];
                q.push(v);
            }
        }
    }

    seg.assign(4 * (L + 2), INF);
    for (int i = 1; i <= M; i++) {
        if (onEdge[i]) continue;
        int a = edges[i].a, b = edges[i].b;
        if (d1[a] >= INF || dn[b] >= INF) continue;
        ll val = d1[a] + edges[i].c + dn[b];
        int lo = out[a], hi = in[b];
        if (lo < hi) chmin(1, 1, L, lo + 1, hi, val);
    }

    for (int i = 1; i <= L; i++) {
        ll ans = query(1, 1, L, i);
        if (ans >= INF) printf("-1\n");
        else printf("%lld\n", ans);
    }
    return 0;
}
// Time: O((N+M) log N + M log L), Memory: O(N+M)
