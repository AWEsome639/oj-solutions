#include <bits/stdc++.h>
using namespace std;

struct MaxFlow {
    int n;
    vector<int> head, to, nxt, cap;
    vector<int> level, it;
    MaxFlow(int n_) : n(n_), head(n_, -1), level(n_), it(n_) {}
    void addEdge(int u, int v, int c) {
        to.push_back(v); cap.push_back(c); nxt.push_back(head[u]); head[u] = (int)to.size() - 1;
        to.push_back(u); cap.push_back(0); nxt.push_back(head[v]); head[v] = (int)to.size() - 1;
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                if (cap[e] > 0 && level[to[e]] < 0) { level[to[e]] = level[u] + 1; q.push(to[e]); }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &e = it[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] > 0 && level[v] == level[u] + 1) {
                int r = dfs(v, t, min(f, cap[e]));
                if (r > 0) { cap[e] -= r; cap[e ^ 1] += r; return r; }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0, INF = 1 << 29;
        while (bfs(s, t)) {
            it = head;
            int f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int H, W;
        cin >> H >> W;
        vector<string> g(H);
        for (int i = 0; i < H; i++) cin >> g[i];
        int NF = H * W;
        MaxFlow mf(2 * NF);
        const int INF = 1 << 28;
        int src = -1, snk = -1;
        for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) {
            char c = g[i][j];
            int id = i * W + j;
            if (c == 'T') continue;
            int cIn = 2 * id, cOut = 2 * id + 1;
            if (c == 'G') mf.addEdge(cIn, cOut, 1);
            else mf.addEdge(cIn, cOut, INF);
            if (c == 'F') src = cIn;
            if (c == 'H') snk = cOut;
            static const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) {
                int ni = i + dx[d], nj = j + dy[d];
                if (ni < 0 || ni >= H || nj < 0 || nj >= W) continue;
                if (g[ni][nj] == 'T') continue;
                mf.addEdge(cOut, 2 * (ni * W + nj), INF);
            }
        }
        if (src < 0 || snk < 0) { cout << 0 << "\n"; continue; }
        cout << mf.maxflow(src, snk) << "\n";
    }
    return 0;
}
