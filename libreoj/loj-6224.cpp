#include <bits/stdc++.h>
using namespace std;
// LOJ 6224 「网络流24题」深海机器人
//
// Every robot walks north/east, so a robot = a unit of flow on the DAG of grid
// edges.  An edge's specimen value can be collected only once, hence between two
// neighbouring grid points put
//     capacity 1, cost -value      (the robot that collects it)
//     capacity INF, cost 0         (any further robot reusing the edge)
// sources  S -> start point (k)   and  destination point -> T (r).
// Running min-cost max-flow of the total robot count and negating the cost gives
// the maximum collectable value.
//
// Coordinate convention (matters!): the input line is "k x y" but the point is
// (y, x) -- the *second* number is the vertical (0..P) coordinate and the third
// the horizontal (0..Q) one.  Self-check with the official sample: both points
// are (0,0)/(2,2), which is why the sample cannot tell the two conventions apart.
static const int MAXV = 512;
struct MCMF {
    struct Edge { int to, cap, rev; long long cost; };
    int n;
    vector<vector<Edge> > g;
    vector<long long> dist;
    vector<int> prevv, preve;
    vector<char> inq;
    MCMF(int n) : n(n), g(n), dist(n), prevv(n), preve(n), inq(n) {}
    void addEdge(int u, int v, int cap, long long cost) {
        Edge a; a.to = v; a.cap = cap; a.cost = cost; a.rev = (int)g[v].size();
        Edge b; b.to = u; b.cap = 0; b.cost = -cost; b.rev = (int)g[u].size();
        g[u].push_back(a); g[v].push_back(b);
    }
    // SPFA (costs on forward edges are negative, so potentials/Dijkstra are out)
    pair<int, long long> flow(int s, int t, int maxf) {
        int f = 0; long long cost = 0;
        const long long INF = (long long)4e18;
        while (maxf > 0) {
            fill(dist.begin(), dist.end(), INF);
            fill(inq.begin(), inq.end(), 0);
            dist[s] = 0;
            queue<int> q; q.push(s); inq[s] = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop(); inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        prevv[e.to] = u; preve[e.to] = i;
                        if (!inq[e.to]) { inq[e.to] = 1; q.push(e.to); }
                    }
                }
            }
            if (dist[t] == INF) break;
            int d = maxf;
            for (int v = t; v != s; v = prevv[v]) d = min(d, g[prevv[v]][preve[v]].cap);
            maxf -= d; f += d;
            cost += (long long)d * dist[t];
            for (int v = t; v != s; v = prevv[v]) {
                Edge &e = g[prevv[v]][preve[v]];
                e.cap -= d;
                g[v][e.rev].cap += d;
            }
        }
        return make_pair(f, cost);
    }
};
int main() {
    int a, b;
    if (scanf("%d %d", &a, &b) != 2) return 0;
    int P, Q;
    if (scanf("%d %d", &P, &Q) != 2) return 0;
    int W = Q + 1, H = P + 1;
    int nV = W * H;
    const int INF = 1 << 29;
    int S = nV, T = nV + 1;
    MCMF mcmf(nV + 2);
    // id(X,Y): X horizontal (0..Q), Y vertical (0..P)
    #define ID(X, Y) ((Y) * W + (X))
    vector<vector<int> > east(H, vector<int>(Q));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < Q; x++) {
            if (scanf("%d", &east[y][x]) != 1) return 0;
            int u = ID(x, y), v = ID(x + 1, y);
            mcmf.addEdge(u, v, 1, -(long long)east[y][x]);
            mcmf.addEdge(u, v, INF, 0);
        }
    vector<vector<int> > north(W, vector<int>(P));
    for (int x = 0; x < W; x++)
        for (int y = 0; y < P; y++) {
            if (scanf("%d", &north[x][y]) != 1) return 0;
            int u = ID(x, y), v = ID(x, y + 1);
            mcmf.addEdge(u, v, 1, -(long long)north[x][y]);
            mcmf.addEdge(u, v, INF, 0);
        }
    int total = 0;
    for (int i = 0; i < a; i++) {
        int k, x, y;
        if (scanf("%d %d %d", &k, &x, &y) != 3) return 0;
        mcmf.addEdge(S, ID(y, x), k, 0);      // point is (y, x)!
        total += k;
    }
    for (int i = 0; i < b; i++) {
        int r, x, y;
        if (scanf("%d %d %d", &r, &x, &y) != 3) return 0;
        mcmf.addEdge(ID(y, x), T, r, 0);      // point is (y, x)!
    }
    pair<int, long long> res = mcmf.flow(S, T, total);
    printf("%lld\n", -res.second);
    return 0;
}
