#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n + 1), sz(n + 1, 1) {
        for (int i = 0; i <= n; i++) p[i] = i;
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};

struct Dinic {
    struct Edge { int to, rev, cap; };
    int N;
    vector<vector<Edge> > g;
    vector<int> level, it;
    Dinic(int N) : N(N), g(N), level(N), it(N) {}
    int addEdge(int s, int t, int cap) {
        Edge a; a.to = t; a.rev = (int)g[t].size(); a.cap = cap;
        Edge b; b.to = s; b.rev = (int)g[s].size(); b.cap = 0;
        g[s].push_back(a); g[t].push_back(b);
        return (int)g[s].size() - 1;
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (size_t i = 0; i < g[u].size(); i++) {
                const Edge& e = g[u][i];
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
        for (int& i = it[u]; i < (int)g[u].size(); i++) {
            Edge& e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                int ret = dfs(e.to, t, min(f, e.cap));
                if (ret > 0) {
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
            for (;;) {
                int f = dfs(s, t, 1 << 30);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};

int n, m;
vector<int> ea, eb, el, ep;

// Returns whether threshold W admits an Eulerian orientation.
// If build is true, fills orient (1: a->b, 2: b->a).
bool feasible(int W, bool build, vector<int>* orient) {
    vector<int> bal(n + 1, 0), gdeg(n + 1, 0);
    vector<int> flexFrom, flexTo, flexId;
    vector<int> forcedKind(m, 0);
    for (int i = 0; i < m; i++) {
        bool ab = el[i] <= W;
        bool ba = ep[i] <= W;
        if (!ab && !ba) return false;
        if (ab && ba) {
            gdeg[ea[i]]++;
            gdeg[eb[i]]++;
            flexFrom.push_back(ea[i]);
            flexTo.push_back(eb[i]);
            flexId.push_back(i);
        } else if (ab) {
            bal[ea[i]]++; bal[eb[i]]--;
            forcedKind[i] = 1;
        } else {
            bal[eb[i]]++; bal[ea[i]]--;
            forcedKind[i] = 2;
        }
    }
    vector<int> outFlex(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        int val = gdeg[v] - bal[v];
        if (val % 2 != 0) return false; // parity = total degree parity
        int o = val / 2;
        if (o < 0 || o > gdeg[v]) return false;
        outFlex[v] = o;
    }
    int F = (int)flexFrom.size();
    int S = 0;
    // edge nodes: 1..F, vertex nodes: F+1..F+n, sink: F+n+1
    int baseV = F + 1;
    int T = baseV + n;
    Dinic din(T + 1);
    vector<pair<int,int> > toAEdge(F);
    for (int k = 0; k < F; k++) {
        int node = 1 + k;
        din.addEdge(S, node, 1);
        int idxA = din.addEdge(node, baseV + flexFrom[k] - 1, 1);
        din.addEdge(node, baseV + flexTo[k] - 1, 1);
        toAEdge[k] = make_pair(node, idxA);
    }
    for (int v = 1; v <= n; v++)
        if (outFlex[v] > 0) din.addEdge(baseV + v - 1, T, outFlex[v]);
    int flow = din.maxflow(S, T);
    if (flow != F) return false;
    if (build) {
        orient->assign(m, 0);
        for (int i = 0; i < m; i++)
            if (forcedKind[i]) (*orient)[i] = forcedKind[i];
        for (int k = 0; k < F; k++) {
            int node = toAEdge[k].first;
            int idxA = toAEdge[k].second;
            // edge node -> a has capacity 0 iff that arc carries flow
            if (din.g[node][idxA].cap == 0) (*orient)[flexId[k]] = 1;
            else (*orient)[flexId[k]] = 2;
        }
    }
    return true;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    ea.resize(m); eb.resize(m); el.resize(m); ep.resize(m);
    vector<int> vals;
    for (int i = 0; i < m; i++) {
        scanf("%d %d %d %d", &ea[i], &eb[i], &el[i], &ep[i]);
        vals.push_back(el[i]); vals.push_back(ep[i]);
    }
    vals.push_back(0);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    if (m == 0) {
        printf("0\n\n");
        return 0;
    }
    // All edges must lie in one connected component containing vertex 1.
    DSU all(n);
    for (int i = 0; i < m; i++) all.unite(ea[i], eb[i]);
    int root = all.find(1);
    for (int i = 0; i < m; i++) {
        if (all.find(ea[i]) != root) {
            printf("NIE\n");
            return 0;
        }
    }

    int lo = 0, hi = (int)vals.size() - 1, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (feasible(vals[mid], false, NULL)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    if (ans == -1) { printf("NIE\n"); return 0; }

    vector<int> orient;
    if (!feasible(vals[ans], true, &orient)) { printf("NIE\n"); return 0; }

    vector<vector<pair<int,int> > > gadj(n + 1);
    for (int i = 0; i < m; i++) {
        if (orient[i] == 1) gadj[ea[i]].push_back(make_pair(eb[i], i));
        else gadj[eb[i]].push_back(make_pair(ea[i], i));
    }
    vector<int> it(n + 1, 0);
    vector<int> stV, stE, ansE;
    stV.push_back(1);
    while (!stV.empty()) {
        int u = stV.back();
        if (it[u] < (int)gadj[u].size()) {
            pair<int,int> e = gadj[u][it[u]++];
            stV.push_back(e.first);
            stE.push_back(e.second);
        } else {
            stV.pop_back();
            if (!stE.empty()) {
                ansE.push_back(stE.back());
                stE.pop_back();
            }
        }
    }
    if ((int)ansE.size() != m) { printf("NIE\n"); return 0; }
    reverse(ansE.begin(), ansE.end());
    printf("%d\n", vals[ans]);
    for (int i = 0; i < m; i++)
        printf("%d%c", ansE[i] + 1, i + 1 == m ? '\n' : ' ');
    return 0;
}
// Time: O(log W * maxflow(n,m)) + O(n+m), Memory: O(n+m)
