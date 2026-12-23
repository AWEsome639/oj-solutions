#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct Edge { int to, rev; int cap; };
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : g(n), level(n), it(n) {}
    void addEdge(int s, int t, int cap) {
        Edge a{t, (int)g[t].size(), cap};
        Edge b{s, (int)g[s].size(), 0};
        g[s].push_back(a); g[t].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (auto &e : g[v]) if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[v] + 1;
                q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    int dfs(int v, int t, int f) {
        if (v == t) return f;
        for (int &i = it[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && level[e.to] == level[v] + 1) {
                int ret = dfs(e.to, t, min(f, e.cap));
                if (ret) {
                    e.cap -= ret;
                    g[e.to][e.rev].cap += ret;
                    return ret;
                }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (int f = dfs(s, t, 1000000000)) flow += f;
        }
        return flow;
    }
};
int main() {
    int n1, n2, n;
    if (scanf("%d %d", &n1, &n2) != 2) return 0;
    scanf("%d", &n);
    vector<int> idO(n1 + 1, -1), idP(n2 + 1, -1);
    int V = 0;
    vector<char> grp(n);
    vector<vector<int>> terms(n);
    for (int i = 0; i < n; ++i) {
        char c;
        scanf(" %c", &c);
        grp[i] = c;
        int x;
        vector<int> vs;
        while (scanf("%d", &x) == 1 && x != -1) {
            if (c == 'A') { // loved organizer -> Z=1, var organizer
                if (idO[x] == -1) idO[x] = V++;
                vs.push_back(idO[x]);
            } else { // group B loved MP -> Z=0, var MP
                if (idP[x] == -1) idP[x] = V++;
                vs.push_back(idP[x]);
            }
        }
        while (scanf("%d", &x) == 1 && x != -1) {
            if (c == 'A') { // hated MP -> Z=1, var MP
                if (idP[x] == -1) idP[x] = V++;
                vs.push_back(idP[x]);
            } else { // hated organizer -> Z=0, var organizer
                if (idO[x] == -1) idO[x] = V++;
                vs.push_back(idO[x]);
            }
        }
        terms[i] = vs;
    }
    int S = V + n, T = V + n + 1;
    Dinic din(T + 1);
    const int INF = 1000000000;
    for (int i = 0; i < n; ++i) {
        int aux = V + i;
        if (grp[i] == 'A') {
            // cost 1 if any variable is 0 (source side): edges var -> aux INF, aux -> T 1
            for (int v : terms[i]) din.addEdge(v, aux, INF);
            din.addEdge(aux, T, 1);
        } else {
            // cost 1 if any variable is 1 (sink side): edges aux -> var INF, S -> aux 1
            for (int v : terms[i]) din.addEdge(aux, v, INF);
            din.addEdge(S, aux, 1);
        }
    }
    int mincost = din.maxflow(S, T);
    printf("%d\n", n - mincost);
    return 0;
}
