#include <bits/stdc++.h>
using namespace std;

// Dinic max flow
struct Dinic {
    struct Edge {
        int to, rev, cap;
    };
    vector<vector<Edge> > g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void addEdge(int u, int v, int cap) {
        g[u].push_back(Edge{v, (int)g[v].size(), cap});
        g[v].push_back(Edge{u, (int)g[u].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t k = 0; k < g[v].size(); ++k) {
                Edge &e = g[v][k];
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int &k = iter[v]; k < (int)g[v].size(); ++k) {
            Edge &e = g[v][k];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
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
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    int r, c, d;
    if (!(cin >> r >> c >> d)) return 0;

    vector<vector<int> > h(r, vector<int>(c, 0));
    vector<vector<int> > has(r, vector<int>(c, 0));

    // Read pillar heights, one digit per cell
    for (int i = 0; i < r; ++i) {
        string s;
        cin >> s;
        while ((int)s.size() < c) {
            string t;
            cin >> t;
            s += t;
        }
        for (int j = 0; j < c; ++j) h[i][j] = s[j] - '0';
    }
    // Read lizard positions
    for (int i = 0; i < r; ++i) {
        string s;
        cin >> s;
        while ((int)s.size() < c) {
            string t;
            cin >> t;
            s += t;
        }
        for (int j = 0; j < c; ++j) has[i][j] = (s[j] == 'L');
    }

    int n = r * c;
    int S = 2 * n, T = 2 * n + 1;
    Dinic din(2 * n + 2);
    const int INF = 1000000000;

    int lizards = 0;
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (h[i][j] <= 0) continue;
            int id = i * c + j;
            int in = 2 * id, out = 2 * id + 1;
            // A pillar can be left at most h times in total
            din.addEdge(in, out, h[i][j]);
            if (has[i][j]) {
                // One lizard starts on this pillar
                din.addEdge(S, in, 1);
                ++lizards;
            }
        }
    }

    // Jump edges between pillars, and escape edges to the sink
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            if (h[i][j] <= 0) continue;
            int id = i * c + j;
            int out = 2 * id + 1;
            // Jumping out needs fewer than d steps to leave the board
            if (i < d || j < d || r - 1 - i < d || c - 1 - j < d) {
                din.addEdge(out, T, INF);
            }
            for (int x = max(0, i - d); x <= min(r - 1, i + d); ++x) {
                for (int y = max(0, j - d); y <= min(c - 1, j + d); ++y) {
                    if (h[x][y] <= 0) continue;
                    if (x == i && y == j) continue;
                    int dx = x - i, dy = y - j;
                    // Planar distance must not exceed d
                    if (dx * dx + dy * dy <= d * d) {
                        int to = x * c + y;
                        din.addEdge(out, 2 * to, INF);
                    }
                }
            }
        }
    }

    int flow = din.maxflow(S, T);
    cout << lizards - flow << endl;
    return 0;
}
