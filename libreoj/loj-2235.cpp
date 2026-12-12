#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e15;

struct Dinic {
    struct Edge { int to, rev; long long cap; };
    vector<vector<Edge>> g;
    vector<int> level, iter;
    Dinic(int n) : g(n), level(n), iter(n) {}
    void addEdge(int u, int v, long long c) {
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (const Edge &e : g[v])
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
        }
        return level[t] >= 0;
    }
    long long dfs(int v, int t, long long f) {
        if (v == t) return f;
        for (int &i = iter[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                long long d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

struct Obj {
    int type;
    long long x, y, r;
    long long x1, y1, x2, y2;
};

static inline long long sq(long long v) { return v * v; }

bool contact(const Obj &a, const Obj &b) {
    if (a.type == 1 && b.type == 1) {
        return sq(a.x - b.x) + sq(a.y - b.y) <= sq(a.r + b.r);
    }
    if (a.type == 2 && b.type == 2) {
        return a.x1 <= b.x2 && b.x1 <= a.x2 &&
               a.y1 <= b.y2 && b.y1 <= a.y2;
    }
    const Obj &c = (a.type == 1 ? a : b);
    const Obj &R = (a.type == 1 ? b : a);
    long long cx = max(R.x1, min(c.x, R.x2));
    long long cy = max(R.y1, min(c.y, R.y2));
    return sq(c.x - cx) + sq(c.y - cy) <= sq(c.r);
}

bool touchesBottom(const Obj &o) {
    if (o.type == 1) return o.y - o.r <= 0;
    return o.y1 <= 0;
}

bool touchesTop(const Obj &o, long long Y) {
    if (o.type == 1) return o.y + o.r >= Y;
    return o.y2 >= Y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long X, Y;
    cin >> X >> Y;
    int n;
    cin >> n;

    vector<Obj> o(n);
    for (int i = 0; i < n; ++i) {
        cin >> o[i].type;
        if (o[i].type == 1) {
            cin >> o[i].x >> o[i].y >> o[i].r;
        } else {
            cin >> o[i].x1 >> o[i].y1 >> o[i].x2 >> o[i].y2;
            if (o[i].x1 > o[i].x2) swap(o[i].x1, o[i].x2);
            if (o[i].y1 > o[i].y2) swap(o[i].y1, o[i].y2);
        }
    }

    int S = 2 * n, T = 2 * n + 1;
    Dinic dinic(2 * n + 2);
    for (int i = 0; i < n; ++i) {
        dinic.addEdge(i, i + n, 1);
        if (touchesBottom(o[i])) dinic.addEdge(S, i, INF);
        if (touchesTop(o[i], Y)) dinic.addEdge(i + n, T, INF);
    }
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (contact(o[i], o[j])) {
                dinic.addEdge(i + n, j, INF);
                dinic.addEdge(j + n, i, INF);
            }

    cout << dinic.maxFlow(S, T) << '\n';
    return 0;
}
