#include <bits/stdc++.h>
using namespace std;

// Simple Dinic max-flow (long long capacities)
struct Dinic {
    struct Edge {
        int to;
        long long cap;
        int rev;
    };
    vector<vector<Edge> > g;
    vector<int> level, iter;

    explicit Dinic(int n) : g(n), level(n), iter(n) {}

    void add_edge(int from, int to, long long cap) {
        Edge a;
        a.to = to;
        a.cap = cap;
        a.rev = (int)g[to].size();
        Edge b;
        b.to = from;
        b.cap = 0;
        b.rev = (int)g[from].size();
        g[from].push_back(a);
        g[to].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t i = 0; i < g[v].size(); ++i) {
                const Edge &e = g[v][i];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, (long long)4e18)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    int nv = n - 1;  // vertical pair rows
    int nh = m - 1;  // horizontal pair columns
    if (nv < 0) nv = 0;
    if (nh < 0) nh = 0;

    vector<vector<long long> > wen(n, vector<long long>(m, 0));
    vector<vector<long long> > li(n, vector<long long>(m, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) cin >> wen[i][j];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) cin >> li[i][j];

    vector<vector<long long> > vw(nv, vector<long long>(m, 0));
    vector<vector<long long> > vl(nv, vector<long long>(m, 0));
    for (int i = 0; i < nv; ++i)
        for (int j = 0; j < m; ++j) cin >> vw[i][j];
    for (int i = 0; i < nv; ++i)
        for (int j = 0; j < m; ++j) cin >> vl[i][j];

    vector<vector<long long> > hw(n, vector<long long>(nh, 0));
    vector<vector<long long> > hl(n, vector<long long>(nh, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < nh; ++j) cin >> hw[i][j];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < nh; ++j) cin >> hl[i][j];

    long long total = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) total += wen[i][j] + li[i][j];
    for (int i = 0; i < nv; ++i)
        for (int j = 0; j < m; ++j) total += vw[i][j] + vl[i][j];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < nh; ++j) total += hw[i][j] + hl[i][j];

    int S = n * m;
    int T = n * m + 1;
    int cnt = n * m + 2;
    int pairs = nv * m + n * nh;
    int totalNodes = cnt + 2 * pairs + 5;

    Dinic din(totalNodes);
    const long long INF = (long long)1e15;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int id = i * m + j;
            if (wen[i][j] > 0) din.add_edge(S, id, wen[i][j]);
            if (li[i][j] > 0) din.add_edge(id, T, li[i][j]);
        }
    }

    // vertical pairs: (i,j) and (i+1,j)
    for (int i = 0; i < nv; ++i) {
        for (int j = 0; j < m; ++j) {
            int u = i * m + j;
            int v = (i + 1) * m + j;
            if (vw[i][j] > 0) {
                int a = cnt++;
                din.add_edge(S, a, vw[i][j]);
                din.add_edge(a, u, INF);
                din.add_edge(a, v, INF);
            }
            if (vl[i][j] > 0) {
                int b = cnt++;
                din.add_edge(b, T, vl[i][j]);
                din.add_edge(u, b, INF);
                din.add_edge(v, b, INF);
            }
        }
    }

    // horizontal pairs: (i,j) and (i,j+1)
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < nh; ++j) {
            int u = i * m + j;
            int v = i * m + j + 1;
            if (hw[i][j] > 0) {
                int a = cnt++;
                din.add_edge(S, a, hw[i][j]);
                din.add_edge(a, u, INF);
                din.add_edge(a, v, INF);
            }
            if (hl[i][j] > 0) {
                int b = cnt++;
                din.add_edge(b, T, hl[i][j]);
                din.add_edge(u, b, INF);
                din.add_edge(v, b, INF);
            }
        }
    }

    long long ans = total - din.maxflow(S, T);
    cout << ans << "\n";
    return 0;
}
