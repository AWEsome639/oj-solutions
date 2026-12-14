#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 305, MAXM = 1005;
static const int INF = 1000000000;
int n, m;
struct Edge { int u, v, w, tre; ll a, b; } es[MAXM];
struct Adj { int to, eid; };
vector<Adj> g[MAXN];
int par[MAXN], pare[MAXN], dep[MAXN];
int ecnt;
vector<int> e_to, e_nxt, e_cap, e_rev;
vector<ll> e_cost;
vector<int> firstArc;
static inline void addArc(int u, int v, int cap, ll cost) {
    int a = ecnt++;
    e_to[a] = v; e_cap[a] = cap; e_cost[a] = cost; e_nxt[a] = firstArc[u]; e_rev[a] = a + 1; firstArc[u] = a;
    int b = ecnt++;
    e_to[b] = u; e_cap[b] = 0;   e_cost[b] = -cost; e_nxt[b] = firstArc[v]; e_rev[b] = a;     firstArc[v] = b;
}
int N, S, TN;
vector<ll> dist; vector<int> cur; vector<char> vis;
ll dfs(int u, ll f) {
    if (u == TN) return f;
    vis[u] = 1;
    for (int e = cur[u]; e != -1; e = e_nxt[e]) {
        cur[u] = e;
        if (e_cap[e] <= 0) continue;
        int v = e_to[e];
        if (vis[v]) continue;
        if (dist[u] + e_cost[e] != dist[v]) continue;
        ll d = dfs(v, min(f, (ll)e_cap[e]));
        if (d > 0) { e_cap[e] -= (int)d; e_cap[e_rev[e]] += (int)d; return d; }
    }
    cur[u] = -1;
    return 0;
}
int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int u, v, w, f; ll a, b;
        if (scanf("%d %d %d %d %lld %lld", &u, &v, &w, &f, &a, &b) != 6) return 0;
        es[i].u = u; es[i].v = v; es[i].w = w; es[i].tre = f; es[i].a = a; es[i].b = b;
        if (f == 1) { g[u].push_back({v, i}); g[v].push_back({u, i}); }
    }
    for (int i = 1; i <= n; i++) { par[i] = 0; pare[i] = -1; dep[i] = 0; }
    { vector<int> st; st.push_back(1); vector<char> vv(n + 1, 0); vv[1] = 1;
      for (size_t qi = 0; qi < st.size(); qi++) { int u = st[qi];
        for (size_t k = 0; k < g[u].size(); k++) { int v = g[u][k].to; if (!vv[v]) { vv[v]=1; par[v]=u; pare[v]=g[u][k].eid; dep[v]=dep[u]+1; st.push_back(v);} } } }
    vector<int> te, ne;
    for (int i = 0; i < m; i++) { if (es[i].tre == 1) te.push_back(i); else ne.push_back(i); }
    int T = (int)te.size(), E = (int)ne.size();
    S = 0; int baseT = 1, baseE = 1 + T; TN = 1 + T + E; N = TN + 1;
    vector<int> tslot(MAXM, -1), eslot(MAXM, -1);
    for (int i = 0; i < T; i++) tslot[te[i]] = i;
    for (int i = 0; i < E; i++) eslot[ne[i]] = i;
    vector<vector<pair<int,int> > > pe(T);
    for (int ei = 0; ei < E; ei++) {
        int id = ne[ei]; int u = es[id].u, v = es[id].v; ll we = es[id].w;
        int x = u, y = v;
        while (dep[x] > dep[y]) { int f = pare[x]; if (es[f].w > we) pe[tslot[f]].push_back(make_pair(ei, es[f].w - (int)we)); x = par[x]; }
        while (dep[y] > dep[x]) { int f = pare[y]; if (es[f].w > we) pe[tslot[f]].push_back(make_pair(ei, es[f].w - (int)we)); y = par[y]; }
        while (x != y) {
            int f = pare[x]; if (es[f].w > we) pe[tslot[f]].push_back(make_pair(ei, es[f].w - (int)we)); x = par[x];
            f = pare[y];     if (es[f].w > we) pe[tslot[f]].push_back(make_pair(ei, es[f].w - (int)we)); y = par[y];
        }
    }
    int maxArcs = 2 * (T + E + 1);
    for (int i = 0; i < T; i++) maxArcs += 2 * (int)pe[i].size();
    e_to.assign(maxArcs, 0); e_nxt.assign(maxArcs, 0); e_cap.assign(maxArcs, 0); e_rev.assign(maxArcs, 0);
    e_cost.assign(maxArcs, 0); firstArc.assign(N, -1); ecnt = 0;
    for (int i = 0; i < T; i++) addArc(S, baseT + i, (int)min<ll>(es[te[i]].b, 2000000000LL), 0);
    for (int i = 0; i < E; i++) addArc(baseE + i, TN, (int)min<ll>(es[ne[i]].a, 2000000000LL), 0);
    for (int i = 0; i < T; i++) for (size_t k = 0; k < pe[i].size(); k++)
        addArc(baseT + i, baseE + pe[i][k].first, INF, -(ll)pe[i][k].second);

    dist.assign(N, 0); cur.assign(N, -1); vis.assign(N, 0);
    vector<int> q(N + 5), pv(N); vector<char> inq(N);
    ll total = 0;
    while (true) {
        for (int i = 0; i < N; i++) { dist[i] = (ll)1e18; inq[i] = 0; }
        int qh = 0, qt = 0; dist[S] = 0; q[qt++] = S; inq[S] = 1;
        while (qh != qt) {
            int u = q[qh++]; if (qh > N) qh = 0; inq[u] = 0;
            ll du = dist[u];
            for (int e = firstArc[u]; e != -1; e = e_nxt[e]) {
                if (e_cap[e] <= 0) continue;
                int v = e_to[e]; ll nd = du + e_cost[e];
                if (nd < dist[v]) { dist[v] = nd; if (!inq[v]) { inq[v]=1; q[qt++]=v; if (qt>N) qt=0; } }
            }
        }
        if (dist[TN] >= 0) break;
        for (int i = 0; i < N; i++) cur[i] = firstArc[i];
        while (true) {
            for (int i = 0; i < N; i++) vis[i] = 0;
            ll f = dfs(S, (ll)INF);
            if (f <= 0) break;
            total += f * dist[TN];
        }
    }
    printf("%lld\n", -total);
    return 0;
}
