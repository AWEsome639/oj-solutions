#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct Dinic {
    int n;
    vector<int> head, nxt, to;
    vector<long long> cap;
    vector<int> level, it;
    Dinic(int n): n(n), head(n, -1), level(n), it(n) {}
    void addEdge(int u, int v, long long c) {
        to.push_back(v); cap.push_back(c); nxt.push_back(head[u]); head[u] = (int)to.size() - 1;
        to.push_back(u); cap.push_back(0); nxt.push_back(head[v]); head[v] = (int)to.size() - 1;
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q; level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int e = head[u]; e != -1; e = nxt[e])
                if (cap[e] > 0 && level[to[e]] < 0) { level[to[e]] = level[u] + 1; q.push(to[e]); }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &e = it[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e] > 0 && level[v] == level[u] + 1) {
                long long d = dfs(v, t, min(f, cap[e]));
                if (d > 0) { cap[e] -= d; cap[e ^ 1] += d; return d; }
            }
        }
        return 0;
    }
    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            for (int i = 0; i < n; i++) it[i] = head[i];
            long long f;
            while ((f = dfs(s, t, (long long)4e18)) > 0) flow += f;
        }
        return flow;
    }
};
const long long INF = (long long)1e15;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int w, h; long long d, f, b;
        scanf("%d %d %lld %lld %lld", &w, &h, &d, &f, &b);
        static char g[55][55];
        for (int i = 0; i < h; i++) scanf("%s", g[i]);
        int n = w * h + 2, S = w * h, TT = w * h + 1;
        Dinic din(n);
        for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) {
            int id = i * w + j;
            bool grass = (g[i][j] == '#');
            if (grass) din.addEdge(S, id, d); else din.addEdge(id, TT, f);
            if (i == 0 || j == 0 || i == h - 1 || j == w - 1) din.addEdge(S, id, INF);
            if (j + 1 < w) { int r = id + 1; din.addEdge(id, r, b); din.addEdge(r, id, b); }
            if (i + 1 < h) { int dn = id + w; din.addEdge(id, dn, b); din.addEdge(dn, id, b); }
        }
        printf("%lld\n", din.maxflow(S, TT));
    }
    return 0;
}
