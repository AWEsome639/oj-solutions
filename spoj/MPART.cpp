#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct E { int to, rev, cap; };
    int n;
    vector<vector<E> > g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, int c) {
        E a; a.to = v; a.rev = (int)g[v].size(); a.cap = c; g[u].push_back(a);
        E b; b.to = u; b.rev = (int)g[u].size() - 1; b.cap = 0; g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; q.push(s); level[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); i++) {
                if (g[u][i].cap > 0 && level[g[u][i].to] < 0) {
                    level[g[u][i].to] = level[u] + 1;
                    q.push(g[u][i].to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            E &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (true) {
                int f = dfs(s, t, 1000000000);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M;
    string line;
    while (cin >> N >> M) {
        getline(cin, line);
        if (N == 0 && M == 0) break;
        vector<vector<int> > allowed(N);
        for (int i = 0; i < N; i++) {
            if (!getline(cin, line)) line = "";
            while (line.find_first_not_of(" \t\r\n") == string::npos) {
                if (!getline(cin, line)) break;
            }
            stringstream ss(line);
            string name;
            ss >> name;
            int g;
            while (ss >> g) {
                if (g >= 0 && g < M) allowed[i].push_back(g);
            }
        }
        auto feasible = [&](int L) -> bool {
            int S = 0;
            int T = N + M + 1;
            Dinic din(T + 1);
            for (int i = 0; i < N; i++) {
                din.addEdge(S, 1 + i, 1);
                for (size_t k = 0; k < allowed[i].size(); k++) {
                    din.addEdge(1 + i, 1 + N + allowed[i][k], 1);
                }
            }
            for (int j = 0; j < M; j++) din.addEdge(1 + N + j, T, L);
            return din.maxflow(S, T) == N;
        };
        int lo = (N + M - 1) / M;
        if (lo < 1) lo = 1;
        int hi = N;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (feasible(mid)) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << "\n";
    }
    return 0;
}
