#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;

int N, S, Q, E;
struct Edge { int a, b; ll w; };
vector<Edge> edges;
vector<vector<pair<int,int>>> adj;

vector<int> parent, pedge, depth;
vector<ll> dist;
vector<int> tin, tout;
vector<ll> near;
vector<ll> gval;
int timer = 0;
vector<int> postorder;

int LOG = 20;
vector<vector<int>> up;
vector<vector<ll>> bestg;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> S >> Q >> E;
    adj.assign(N+1, {});
    edges.resize(N);
    for (int i = 1; i <= N-1; i++) {
        int a,b; ll w; cin >> a >> b >> w;
        edges[i] = {a,b,w};
        adj[a].push_back({b,i});
        adj[b].push_back({a,i});
    }
    vector<bool> isShop(N+1, false);
    for (int i = 0; i < S; i++) { int c; cin >> c; isShop[c] = true; }

    parent.assign(N+1, 0); pedge.assign(N+1, 0);
    depth.assign(N+1, 0); dist.assign(N+1, 0);
    tin.assign(N+1, 0); tout.assign(N+1, 0);
    vector<bool> vis(N+1, false);
    vector<int> stk;
    stk.push_back(E); vis[E] = true;
    while (!stk.empty()) {
        int v = stk.back();
        if (tin[v] == 0) { tin[v] = ++timer; postorder.push_back(v); }
        bool pushed = false;
        for (auto &pr : adj[v]) {
            int to = pr.first, eid = pr.second;
            if (!vis[to]) {
                vis[to] = true;
                parent[to] = v; pedge[to] = eid;
                depth[to] = depth[v]+1;
                dist[to] = dist[v]+edges[eid].w;
                stk.push_back(to); pushed = true; break;
            }
        }
        if (!pushed) { tout[v] = timer; stk.pop_back(); }
    }
    vector<int> edgeChild(N, 0);
    for (int v = 1; v <= N; v++) if (v != E) edgeChild[pedge[v]] = v;

    near.assign(N+1, INF);
    for (int v = 1; v <= N; v++) if (isShop[v]) near[v] = 0;
    for (int idx = (int)postorder.size()-1; idx >= 0; idx--) {
        int v = postorder[idx];
        for (auto &pr : adj[v]) {
            int to = pr.first;
            if (parent[to] == v) {
                if (near[to] < INF) near[v] = min(near[v], near[to]+edges[pedge[to]].w);
            }
        }
    }

    gval.assign(N+1, 0);
    for (int v = 1; v <= N; v++) gval[v] = (near[v] >= INF ? INF : near[v] - dist[v]);

    up.assign(LOG, vector<int>(N+1, 0));
    bestg.assign(LOG, vector<ll>(N+1, INF));
    for (int v = 1; v <= N; v++) {
        up[0][v] = parent[v];
        bestg[0][v] = gval[v];
    }
    for (int k = 1; k < LOG; k++) {
        for (int v = 1; v <= N; v++) {
            int mid = up[k-1][v];
            up[k][v] = (mid == 0 ? 0 : up[k-1][mid]);
            bestg[k][v] = bestg[k-1][v];
            if (mid != 0) bestg[k][v] = min(bestg[k][v], bestg[k-1][mid]);
        }
    }

    auto inSub = [&](int x, int r) {
        return tin[x] <= tin[r] && tin[r] <= tout[x];
    };

    while (Q--) {
        int I, R; cin >> I >> R;
        int x = edgeChild[I];
        if (x == 0 || !inSub(x, R)) {
            cout << "escaped\n";
            continue;
        }
        ll ans = near[R];
        ll rg = gval[R];
        int cur = R;
        for (int k = LOG-1; k >= 0; k--) {
            if (depth[up[k][cur]] >= depth[x]) {
                rg = min(rg, bestg[k][cur]);
                cur = up[k][cur];
            }
        }
        if (rg < INF) ans = min(ans, dist[R] + rg);
        if (gval[x] < INF) ans = min(ans, dist[R] + gval[x]);
        if (ans >= INF/2) cout << "oo\n";
        else cout << ans << "\n";
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N log N)
