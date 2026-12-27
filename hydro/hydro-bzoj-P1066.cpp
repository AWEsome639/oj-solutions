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
        for (int &i = iter[v]; i < (int)g[v].size(); i++) {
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
            if (level[t] < 0) return flow;
            fill(iter.begin(), iter.end(), 0);
            int f;
            while ((f = dfs(s, t, INF)) > 0) {
                flow += f;
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c, d;
    cin >> r >> c >> d;
    vector<string> grid(r);
    for (int i = 0; i < r; i++) cin >> grid[i];
    vector<string> lizard(r);
    for (int i = 0; i < r; i++) cin >> lizard[i];

    int N = r * c;
    int S = 2 * N;
    int T = 2 * N + 1;
    Dinic din(2 * N + 2);

    const int INF = 1e9;
    int total_lizards = 0;

    auto id = [&](int i, int j) { return i * c + j; };

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (grid[i][j] == '0') continue;
            int in = id(i, j) * 2;
            int out = in + 1;
            int h = grid[i][j] - '0';
            din.add_edge(in, out, h);
            if (lizard[i][j] == 'L') {
                din.add_edge(S, in, 1);
                total_lizards++;
            }
            // jump to other stones
            for (int ni = 0; ni < r; ni++) {
                for (int nj = 0; nj < c; nj++) {
                    if (grid[ni][nj] == '0') continue;
                    if (ni == i && nj == j) continue;
                    int dist2 = (i - ni) * (i - ni) + (j - nj) * (j - nj);
                    if (dist2 <= d * d) {
                        int nin = id(ni, nj) * 2;
                        din.add_edge(out, nin, INF);
                    }
                }
            }
            // jump out of board
            if (i - d < 0 || i + d >= r || j - d < 0 || j + d >= c) {
                din.add_edge(out, T, INF);
            }
        }
    }

    int flow = din.max_flow(S, T);
    cout << total_lizards - flow << "\n";

    return 0;
}
