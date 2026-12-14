#include <bits/stdc++.h>
using namespace std;

int n, m, k, a, b;
vector<string> grid;
int dx[8], dy[8], ndir;

int bfsDist(int sx, int sy, int tx, int ty) {
    if (sx == tx && sy == ty) return 0;
    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pair<int,int>> q;
    dist[sx][sy] = 0;
    q.push({sx, sy});
    while (!q.empty()) {
        int x = q.front().first, y = q.front().second; q.pop();
        if (x == tx && y == ty) return dist[x][y];
        for (int d = 0; d < ndir; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] == '*') continue;
            if (dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return -1;
}

struct Edge {
    int to, cap, rev;
    long long cost;
};
vector<vector<Edge>> g;

void addEdge(int u, int v, int cap, long long cost) {
    g[u].push_back({v, cap, (int)g[v].size(), cost});
    g[v].push_back({u, 0, (int)g[u].size() - 1, -cost});
}

int main() {
    scanf("%d %d %d %d %d", &n, &m, &k, &a, &b);
    grid.resize(n);
    for (int i = 0; i < n; i++) cin >> grid[i];
    vector<pair<int,int>> S(k), T(k);
    for (int i = 0; i < k; i++) { scanf("%d %d", &S[i].first, &S[i].second); S[i].first--; S[i].second--; }
    for (int i = 0; i < k; i++) { scanf("%d %d", &T[i].first, &T[i].second); T[i].first--; T[i].second--; }

    int deltas[8][2] = {{a,b},{a,-b},{-a,b},{-a,-b},{b,a},{b,-a},{-b,a},{-b,-a}};
    ndir = 0;
    for (int d = 0; d < 8; d++) {
        bool dup = false;
        for (int e = 0; e < ndir; e++)
            if (dx[e] == deltas[d][0] && dy[e] == deltas[d][1]) dup = true;
        if (!dup) { dx[ndir] = deltas[d][0]; dy[ndir] = deltas[d][1]; ndir++; }
    }

    int N = 2 * k + 2;
    int Src = 2 * k, Sink = 2 * k + 1;
    g.resize(N);
    const long long INF = 1e18;
    for (int i = 0; i < k; i++) {
        addEdge(Src, i, 1, 0);
        addEdge(k + i, Sink, 1, 0);
    }
    for (int i = 0; i < k; i++) {
        vector<vector<int>> dist(n, vector<int>(m, -1));
        queue<pair<int,int>> q;
        dist[S[i].first][S[i].second] = 0;
        q.push(S[i]);
        while (!q.empty()) {
            int x = q.front().first, y = q.front().second; q.pop();
            for (int d = 0; d < ndir; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                if (grid[nx][ny] == '*') continue;
                if (dist[nx][ny] == -1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        for (int j = 0; j < k; j++) {
            int d = dist[T[j].first][T[j].second];
            if (d >= 0) addEdge(i, k + j, 1, d);
        }
    }

    vector<long long> pot(N, 0), distv(N);
    vector<int> prevv(N), preve(N);
    long long total = 0;
    int flow = 0;
    while (flow < k) {
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
        fill(distv.begin(), distv.end(), INF);
        distv[Src] = 0;
        pq.push({0, Src});
        while (!pq.empty()) {
            long long d = pq.top().first; int u = pq.top().second; pq.pop();
            if (distv[u] < d) continue;
            for (int e = 0; e < (int)g[u].size(); e++) {
                Edge &ed = g[u][e];
                if (ed.cap > 0) {
                    long long nd = d + ed.cost + pot[u] - pot[ed.to];
                    if (nd < distv[ed.to]) {
                        distv[ed.to] = nd;
                        prevv[ed.to] = u; preve[ed.to] = e;
                        pq.push({nd, ed.to});
                    }
                }
            }
        }
        if (distv[Sink] == INF) break;
        for (int v = 0; v < N; v++) if (distv[v] < INF) pot[v] += distv[v];
        int add = k - flow;
        for (int v = Sink; v != Src; v = prevv[v]) add = min(add, g[prevv[v]][preve[v]].cap);
        for (int v = Sink; v != Src; v = prevv[v]) {
            Edge &ed = g[prevv[v]][preve[v]];
            ed.cap -= add;
            g[v][ed.rev].cap += add;
        }
        total += add * pot[Sink];
        flow += add;
    }
    printf("%lld\n", total);
    return 0;
}
// Time: O(k^2 grid + k * E log V), Memory: O(k^2 + grid)
