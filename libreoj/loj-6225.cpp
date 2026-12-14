#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)1e18;

struct Edge {
    int to, rev;
    ll cap, cost, flow;
};

int main() {
    int car, P, Q;
    scanf("%d%d%d", &car, &P, &Q);
    vector<vector<int>> grid(Q + 1, vector<int>(P + 1));
    for (int r = 1; r <= Q; r++)
        for (int c = 1; c <= P; c++)
            scanf("%d", &grid[r][c]);

    int V = Q * P;
    auto inId = [&](int r, int c) { return ((r - 1) * P + (c - 1)) + 1; };
    int N = 2 * V + 3, S = 2 * V + 1, T = 2 * V + 2;
    vector<vector<Edge>> adj(N + 1);

    auto addEdge = [&](int u, int v, ll cap, ll cost) {
        adj[u].push_back({v, (int)adj[v].size(), cap, cost, 0});
        adj[v].push_back({u, (int)adj[u].size() - 1, 0, -cost, 0});
    };

    for (int r = 1; r <= Q; r++) {
        for (int c = 1; c <= P; c++) {
            if (grid[r][c] == 1) continue;
            int u = inId(r, c), o = u + V;
            if (grid[r][c] == 2) {
                addEdge(u, o, 1, -1);
                addEdge(u, o, INF, 0);
            } else {
                addEdge(u, o, INF, 0);
            }
        }
    }
    for (int r = 1; r <= Q; r++) {
        for (int c = 1; c <= P; c++) {
            if (grid[r][c] == 1) continue;
            int u = inId(r, c), o = u + V;
            if (r < Q && grid[r + 1][c] != 1)
                addEdge(o, inId(r + 1, c), INF, 0);
            if (c < P && grid[r][c + 1] != 1)
                addEdge(o, inId(r, c + 1), INF, 0);
        }
    }
    addEdge(S, inId(1, 1), car, 0);
    addEdge(inId(Q, P) + V, T, INF, 0);

    ll flow = 0, cost = 0;
    vector<ll> dist(N + 1);
    vector<int> prevv(N + 1), preve(N + 1);
    while (true) {
        fill(dist.begin(), dist.end(), INF);
        vector<char> inq(N + 1, 0);
        queue<int> q;
        dist[S] = 0;
        q.push(S); inq[S] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = 0;
            for (int i = 0; i < (int)adj[u].size(); i++) {
                Edge &e = adj[u][i];
                if (e.cap > e.flow && dist[e.to] > dist[u] + e.cost) {
                    dist[e.to] = dist[u] + e.cost;
                    prevv[e.to] = u; preve[e.to] = i;
                    if (!inq[e.to]) { q.push(e.to); inq[e.to] = 1; }
                }
            }
        }
        if (dist[T] == INF) break;
        ll f = INF;
        for (int v = T; v != S; v = prevv[v]) {
            Edge &e = adj[prevv[v]][preve[v]];
            f = min(f, e.cap - e.flow);
        }
        flow += f;
        cost += f * dist[T];
        for (int v = T; v != S; v = prevv[v]) {
            Edge &e = adj[prevv[v]][preve[v]];
            e.flow += f;
            adj[v][e.rev].flow -= f;
        }
    }

    auto cellOf = [&](int v) {
        int idx = v - 1;
        int r = idx / P + 1, c = idx % P + 1;
        return make_pair(r, c);
    };

    vector<vector<int>> paths;
    for (int cp = 0; cp < flow; cp++) {
        int r = 1, c = 1;
        vector<int> dirs;
        while (!(r == Q && c == P)) {
            int u = inId(r, c), o = u + V;
            int nr = r, nc = c, dir = -1;
            for (Edge &e : adj[o]) {
                if (e.cap > 0 && e.flow > 0) {
                    pair<int,int> nxt = cellOf(e.to);
                    nr = nxt.first; nc = nxt.second;
                    dir = (nr == r) ? 1 : 0;
                    e.flow--;
                    adj[e.to][e.rev].flow--;
                    break;
                }
            }
            dirs.push_back(dir);
            r = nr; c = nc;
        }
        paths.push_back(dirs);
    }

    for (int i = 0; i < (int)paths.size(); i++) {
        for (int d : paths[i]) {
            printf("%d %d\n", i + 1, d);
        }
    }
    return 0;
}
// Time: O(F * (VE) SPFA), Memory: O(V+E)
