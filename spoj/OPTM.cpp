#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
const int MAXM = 6005 * 2; // 双向边
const int INF = 1 << 30;

inline int readint() {
    static const int BS = 1 << 15;
    static char buf[BS], *st = buf + BS, *ed = buf + BS;
    auto gc = [&]() -> int {
        if (st == ed) {
            st = buf;
            ed = buf + fread(buf, 1, BS, stdin);
            if (st == ed) return EOF;
        }
        return (unsigned char)*st++;
    };
    int x = 0, f = 1, c = gc();
    while (c < '0' || c > '9') { if (c == '-') f = -1; c = gc(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * f;
}

struct Edge {
    int to, rev;
    int cap;
};

struct Dinic {
    vector<Edge> g[MAXN];
    int level[MAXN], iter[MAXN];
    int n;

    void init(int _n) {
        n = _n;
        for (int i = 0; i <= n; ++i) g[i].clear();
    }

    void add(int from, int to, int cap) {
        g[from].push_back({to, (int)g[to].size(), cap});
        g[to].push_back({from, (int)g[from].size() - 1, 0});
    }

    void add_undirected(int u, int v, int cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, cap});
    }

    void bfs(int s) {
        fill(level, level + n + 1, -1);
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

    int dfs(int v, int t, int up) {
        if (v == t) return up;
        for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                int d = dfs(e.to, t, min(up, e.cap));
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
        while (true) {
            bfs(s);
            if (level[t] < 0) break;
            fill(iter, iter + n + 1, 0);
            int f;
            while ((f = dfs(s, t, INF)) > 0) {
                flow += f;
            }
        }
        return flow;
    }

    void reachable_from_source(int s, vector<bool> &vis) {
        vis.assign(n + 1, false);
        queue<int> q;
        q.push(s);
        vis[s] = true;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto &e : g[v]) {
                if (e.cap > 0 && !vis[e.to]) {
                    vis[e.to] = true;
                    q.push(e.to);
                }
            }
        }
    }
};

int N, M, K;
vector<pair<int, int>> edges;
int known[MAXN]; // -1: unknown, >=0: known mark

int mark[MAXN];

int main() {
    int T = readint();
    while (T--) {
        N = readint();
        M = readint();
        edges.clear();
        for (int i = 0; i < M; ++i) {
            int u = readint(), v = readint();
            edges.emplace_back(u, v);
        }
        K = readint();
        fill(known, known + N + 1, -1);
        for (int i = 0; i < K; ++i) {
            int u = readint(), p = readint();
            known[u] = p;
        }
        fill(mark, mark + N + 1, 0);

        Dinic dinic;
        const int S = 0, T = N + 1;
        for (int bit = 0; bit < 31; ++bit) {
            dinic.init(N + 2);
            // Add undirected edges
            for (auto &e : edges) {
                int u = e.first, v = e.second;
                dinic.add_undirected(u, v, 1);
            }
            // Add source/sink edges for known nodes
            for (int i = 1; i <= N; ++i) {
                if (known[i] != -1) {
                    if ((known[i] >> bit) & 1) {
                        dinic.add(S, i, INF);
                    } else {
                        dinic.add(i, T, INF);
                    }
                }
            }
            dinic.maxflow(S, T);
            vector<bool> vis;
            dinic.reachable_from_source(S, vis);
            for (int i = 1; i <= N; ++i) {
                if (vis[i]) {
                    mark[i] |= (1 << bit);
                }
            }
        }
        for (int i = 1; i <= N; ++i) {
            printf("%d\n", mark[i]);
        }
    }
    return 0;
}
