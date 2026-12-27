#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, rev;
    long long cap;
};

class Dinic {
public:
    int n;
    vector<vector<Edge>> g;
    vector<int> level, iter;

    Dinic(int n) : n(n), g(n), level(n), iter(n) {}

    void add_edge(int from, int to, long long cap) {
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size() - 1, 0});
    }

    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto &e : g[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
    }

    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); i++) {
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

    long long max_flow(int s, int t) {
        long long flow = 0;
        const long long INF = 1e18;
        while (true) {
            bfs(s);
            if (level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, INF)) > 0) {
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<long long> P(N + 1);
    for (int i = 1; i <= N; i++) {
        cin >> P[i];
    }

    // nodes: 0 = source, 1..M = user groups, M+1..M+N = stations, M+N+1 = sink
    int S = 0;
    int T = M + N + 1;
    Dinic dinic(T + 1);

    const long long INF = 1e18;

    long long total_profit = 0;

    for (int i = 1; i <= M; i++) {
        int A, B;
        long long C;
        cin >> A >> B >> C;
        total_profit += C;
        // source -> group i
        dinic.add_edge(S, i, C);
        // group i -> station A
        dinic.add_edge(i, M + A, INF);
        // group i -> station B
        dinic.add_edge(i, M + B, INF);
    }

    for (int j = 1; j <= N; j++) {
        // station j -> sink
        dinic.add_edge(M + j, T, P[j]);
    }

    long long min_cut = dinic.max_flow(S, T);
    long long ans = total_profit - min_cut;
    cout << ans << "\n";

    return 0;
}
