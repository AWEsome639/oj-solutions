#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to, cap, rev;
};

vector<vector<Edge>> g;
vector<int> level, iter;

void addEdge(int u, int v, int cap) {
    g[u].push_back({v, cap, (int)g[v].size()});
    g[v].push_back({u, 0, (int)g[u].size() - 1});
}

bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto &e : g[u]) {
            if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
    }
    return level[t] >= 0;
}

int dfs(int u, int t, int f) {
    if (u == t) return f;
    for (int &i = iter[u]; i < (int)g[u].size(); i++) {
        Edge &e = g[u][i];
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

int maxFlow(int s, int t) {
    int flow = 0;
    while (bfs(s, t)) {
        fill(iter.begin(), iter.end(), 0);
        int f;
        while ((f = dfs(s, t, INT_MAX)) > 0) flow += f;
    }
    return flow;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<string> grid(N);
    for (int i = 0; i < N; i++) cin >> grid[i];

    int total = 0;
    vector<vector<int>> id(N, vector<int>(M, -1));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            char c = grid[i][j];
            if (c == 'R' || c == 'W') {
                id[i][j] = total++;
            } else if (c == 'G') {
                id[i][j] = total;
                total += 2;
            }
        }
    }
    int S = total, T = total + 1;
    g.assign(T + 1, {});
    level.resize(T + 1);
    iter.resize(T + 1);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            char c = grid[i][j];
            if (c == 'R') addEdge(S, id[i][j], 1);
            else if (c == 'W') addEdge(id[i][j], T, 1);
            else if (c == 'G') addEdge(id[i][j], id[i][j] + 1, 1);
        }
    }
    // R -> G
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] != 'R') continue;
            if (j + 1 < M && grid[i][j + 1] == 'G')
                addEdge(id[i][j], id[i][j + 1], 1);
            if (i + 1 < N && grid[i + 1][j] == 'G')
                addEdge(id[i][j], id[i + 1][j], 1);
        }
    }
    // G -> W
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] != 'G') continue;
            int gout = id[i][j] + 1;
            if (j + 1 < M && grid[i][j + 1] == 'W')
                addEdge(gout, id[i][j + 1], 1);
            if (i + 1 < N && grid[i + 1][j] == 'W')
                addEdge(gout, id[i + 1][j], 1);
        }
    }
    cout << maxFlow(S, T) << "\n";
    return 0;
}
// Time: O(V^2 E), Memory: O(V+E)
