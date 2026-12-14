#include <bits/stdc++.h>
using namespace std;

struct Edge { int to, rev; double cap; };

int N, M;
vector<int> A, B;
vector<vector<int> > allow;
vector<vector<Edge> > g;
vector<int> level, iter;

void addEdge(int u, int v, double c) {
    g[u].push_back((Edge){v, (int)g[v].size(), c});
    g[v].push_back((Edge){u, (int)g[u].size() - 1, 0.0});
}

bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (size_t i = 0; i < g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 1e-9 && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
    }
    return level[t] >= 0;
}

double dfs(int u, int t, double f) {
    if (u == t) return f;
    for (int &i = iter[u]; i < (int)g[u].size(); i++) {
        Edge &e = g[u][i];
        if (e.cap > 1e-9 && level[e.to] == level[u] + 1) {
            double d = dfs(e.to, t, min(f, e.cap));
            if (d > 1e-9) {
                e.cap -= d;
                g[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

double maxflow(int s, int t) {
    double flow = 0;
    while (bfs(s, t)) {
        fill(iter.begin(), iter.end(), 0);
        double f;
        while ((f = dfs(s, t, 1e18)) > 1e-9) flow += f;
    }
    return flow;
}

bool check(double T) {
    int S = 0, Tk = N + M + 1;
    g.assign(Tk + 1, vector<Edge>());
    level.assign(Tk + 1, -1);
    iter.assign(Tk + 1, 0);
    double need = 0;
    for (int i = 1; i <= M; i++) addEdge(S, i, (double)B[i] * T);
    for (int j = 1; j <= N; j++) {
        addEdge(M + j, Tk, (double)A[j]);
        need += A[j];
    }
    for (int i = 1; i <= M; i++)
        for (int j = 1; j <= N; j++)
            if (allow[i][j]) addEdge(i, M + j, 1e18);
    return maxflow(S, Tk) + 1e-9 >= need;
}

int main() {
    scanf("%d%d", &N, &M);
    A.assign(N + 1, 0);
    B.assign(M + 1, 0);
    for (int j = 1; j <= N; j++) scanf("%d", &A[j]);
    for (int i = 1; i <= M; i++) scanf("%d", &B[i]);
    allow.assign(M + 1, vector<int>(N + 1, 0));
    for (int i = 1; i <= M; i++)
        for (int j = 1; j <= N; j++)
            scanf("%d", &allow[i][j]);
    double lo = 0, hi = 1e7;
    for (int it = 0; it < 80; it++) {
        double mid = (lo + hi) / 2;
        if (check(mid)) hi = mid;
        else lo = mid;
    }
    printf("%.6f\n", hi);
    return 0;
}
// Time: O(it * V^2 E), Memory: O(V+E)
