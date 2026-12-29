#include <bits/stdc++.h>
using namespace std;
struct Dinic {
    struct E { int to, rev, cap; };
    int n;
    vector<vector<E> > g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    int addEdge(int u, int v, int c) {
        int idx = (int)g[u].size();
        E a; a.to = v; a.rev = (int)g[v].size(); a.cap = c; g[u].push_back(a);
        E b; b.to = u; b.rev = idx; b.cap = 0; g[v].push_back(b);
        return idx;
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
    int maxflow(int s, int t, int limit) {
        int flow = 0;
        while (flow < limit && bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (flow < limit) {
                int f = dfs(s, t, limit - flow);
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
    int K, N;
    int caseNo = 0;
    string line;
    while (cin >> K >> N) {
        getline(cin, line);
        if (K == 0 && N == 0) break;
        vector<vector<int> > adj(N + 1);
        for (int i = 1; i <= N; i++) {
            if (!getline(cin, line)) line = "";
            // if line empty (e.g. stray blank), try read next
            while (line.find_first_not_of(" \t\r\n") == string::npos) {
                if (!getline(cin, line)) break;
            }
            stringstream ss(line);
            int v;
            while (ss >> v) {
                if (v >= 1 && v <= N && v != i) adj[i].push_back(v);
            }
        }
        caseNo++;
        if (caseNo > 1) cout << "\n";
        cout << "Case " << caseNo << ":\n";
        int totalNodes = 2 * N;
        Dinic din(totalNodes);
        const int INF = K + 1;
        auto IN = [](int v) { return 2 * (v - 1); };
        auto OUT = [](int v) { return 2 * (v - 1) + 1; };
        for (int v = 1; v <= N; v++) {
            int cap = (v == 1 || v == 2) ? INF : 1;
            din.addEdge(IN(v), OUT(v), cap);
        }
        struct Rec { int u, v, idx, orig; };
        vector<Rec> recs;
        for (int u = 1; u <= N; u++) {
            for (size_t e = 0; e < adj[u].size(); e++) {
                int v = adj[u][e];
                int idx = din.addEdge(OUT(u), IN(v), INF);
                Rec r; r.u = OUT(u); r.v = v; r.idx = idx; r.orig = INF;
                recs.push_back(r);
            }
        }
        int S = OUT(1), T = IN(2);
        int flow = din.maxflow(S, T, K);
        if (flow < K) {
            cout << "Impossible\n";
        } else {
            // record remaining flow on each adjacency edge
            vector<int> flowLeft(recs.size(), 0);
            vector<vector<pair<int,int> > > outEdges(totalNodes);
            for (size_t i = 0; i < recs.size(); i++) {
                int rem = din.g[recs[i].u][recs[i].idx].cap;
                int fl = recs[i].orig - rem;
                if (fl > 0) {
                    flowLeft[i] = fl;
                    outEdges[recs[i].u].push_back(make_pair(recs[i].v, (int)i));
                }
            }
            for (int p = 0; p < K; p++) {
                vector<int> path;
                path.push_back(1);
                int cur = 1;
                bool ok = true;
                for (int step = 0; step <= N + 2; step++) {
                    if (cur == 2) break;
                    int ou = OUT(cur);
                    int chosen = -1;
                    for (size_t t = 0; t < outEdges[ou].size(); t++) {
                        int ei = outEdges[ou][t].second;
                        if (flowLeft[ei] > 0) { chosen = ei; break; }
                    }
                    if (chosen < 0) { ok = false; break; }
                    flowLeft[chosen]--;
                    int nv = recs[chosen].v;
                    path.push_back(nv);
                    cur = nv;
                }
                if (!ok || cur != 2) { cout << "Impossible\n"; break; }
                for (size_t j = 0; j < path.size(); j++) {
                    if (j) cout << ' ';
                    cout << path[j];
                }
                cout << "\n";
            }
        }
    }
    cout << "\n";
    return 0;
}
