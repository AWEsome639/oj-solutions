#include <bits/stdc++.h>
using namespace std;

struct Dinic {
    struct Edge {
        int to, rev;
        int cap;
    };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void add_edge(int from, int to, int cap) {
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
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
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
    int max_flow(int s, int t) {
        int flow = 0;
        const int INF = 1e9;
        while (true) {
            bfs(s);
            if (level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            int f;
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
    while (cin >> N && N != -1) {
        cin >> M;
        vector<int> pts(N + 1);
        for (int i = 1; i <= N; ++i) cin >> pts[i];
        vector<pair<int,int>> matches;
        int cntN = 0;
        for (int k = 0; k < M; ++k) {
            int a, b;
            cin >> a >> b;
            if (a == N || b == N) {
                cntN++;
            } else {
                matches.push_back({a, b});
            }
        }
        if (N == 1) {
            cout << "YES\n";
            continue;
        }
        long long target = pts[N] + 2LL * cntN;
        vector<int> cap(N + 1, 0);
        bool ok = true;
        for (int i = 1; i < N; ++i) {
            long long c = target - 1 - pts[i];
            if (c < 0) {
                ok = false;
                break;
            }
            cap[i] = (int)c;
        }
        if (!ok) {
            cout << "NO\n";
            continue;
        }
        int S = 0;
        int matchStart = 1;
        int teamStart = matchStart + (int)matches.size();
        int T = teamStart + N;
        Dinic din(T + 1);
        for (int idx = 0; idx < (int)matches.size(); ++idx) {
            int node = matchStart + idx;
            din.add_edge(S, node, 2);
            int a = matches[idx].first;
            int b = matches[idx].second;
            din.add_edge(node, teamStart + a - 1, 2);
            din.add_edge(node, teamStart + b - 1, 2);
        }
        for (int i = 1; i < N; ++i) {
            din.add_edge(teamStart + i - 1, T, cap[i]);
        }
        int need = 2 * (int)matches.size();
        int flow = din.max_flow(S, T);
        if (flow == need) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
