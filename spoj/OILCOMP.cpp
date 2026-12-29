#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Dinic {
    struct Edge { int to, rev; ll cap; };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, ll cap) {
        Edge a{v, (int)g[v].size(), cap};
        Edge b{u, (int)g[u].size(), 0};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        q.push(s);
        level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                ll got = dfs(e.to, t, min(f, e.cap));
                if (got > 0) {
                    e.cap -= got;
                    g[e.to][e.rev].cap += got;
                    return got;
                }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll flow = 0;
        const ll INF = (ll)4e18;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll f = dfs(s, t, INF)) flow += f;
        }
        return flow;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 1; tc <= T; tc++) {
        int W, H;
        if (!(cin >> W >> H)) break;
        vector<vector<ll>> a(W, vector<ll>(H, 0));
        ll total = 0;
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) { cin >> a[x][y]; total += a[x][y]; }
        int V = W * H + 2;
        int S = W * H, Tnode = W * H + 1;
        Dinic din(V);
        const ll INF = (ll)1e15;
        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int id = y * W + x;
                if ((x + y) % 2 == 0) {
                    din.addEdge(S, id, a[x][y]);
                    for (int d = 0; d < 4; d++) {
                        int nx = x + dx[d], ny = y + dy[d];
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                        int nid = ny * W + nx;
                        din.addEdge(id, nid, INF);
                    }
                } else {
                    din.addEdge(id, Tnode, a[x][y]);
                }
            }
        }
        ll cut = din.maxflow(S, Tnode);
        cout << "Case " << tc << ": " << (total - cut) << "\n";
    }
    return 0;
}
