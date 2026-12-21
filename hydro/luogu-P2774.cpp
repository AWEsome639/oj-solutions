#include <bits/stdc++.h>
using namespace std;

// Max weight independent set on grid graph (bipartite)
// Use min-cut / max-flow: total - mincut
// Since graph is bipartite, we can use Dinic.

struct Dinic {
    struct Edge {
        int to, rev;
        long long cap;
    };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void add_edge(int from, int to, long long cap) {
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size()-1, 0});
    }
    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while(!q.empty()) {
            int v = q.front(); q.pop();
            for(auto &e : g[v]) {
                if(e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
    }
    long long dfs(int v, int t, long long f) {
        if(v == t) return f;
        for(int &i = iter[v]; i < (int)g[v].size(); i++) {
            Edge &e = g[v][i];
            if(e.cap > 0 && level[v] < level[e.to]) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if(d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    long long max_flow(int s, int t) {
        long long flow = 0;
        const long long INF = (long long)1e18;
        while(true) {
            bfs(s);
            if(level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while((f = dfs(s, t, INF)) > 0) {
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<vector<long long>> a(m, vector<long long>(n));
    long long total = 0;
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            cin >> a[i][j];
            total += a[i][j];
        }
    }
    // Node indexing: 0..m*n-1 for cells, source = m*n, sink = m*n+1
    int N = m * n;
    int S = N, T = N + 1;
    Dinic dinic(N + 2);
    const long long INF = (long long)1e18;
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            int id = i * n + j;
            if((i + j) % 2 == 0) {
                // left side: connect from source
                dinic.add_edge(S, id, a[i][j]);
                // connect to right side neighbors
                for(int k = 0; k < 4; k++) {
                    int ni = i + dx[k], nj = j + dy[k];
                    if(ni >= 0 && ni < m && nj >= 0 && nj < n) {
                        int nid = ni * n + nj;
                        dinic.add_edge(id, nid, INF);
                    }
                }
            } else {
                // right side: connect to sink
                dinic.add_edge(id, T, a[i][j]);
            }
        }
    }
    long long mincut = dinic.max_flow(S, T);
    cout << total - mincut << "\n";
    return 0;
}
