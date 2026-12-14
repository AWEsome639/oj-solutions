#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int> > adj;
vector<int> color;
vector<pair<int, int> > edges;

void colorBFS() {
    color.assign(n + 1, -1);
    for (int s = 1; s <= n; s++) {
        if (color[s] != -1) continue;
        color[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                }
            }
        }
    }
}

vector<int> matchL, matchR, distv;

bool bfs() {
    queue<int> q;
    bool found = false;
    for (int u = 1; u <= n; u++) {
        if (color[u] != 0) continue;
        if (matchL[u] == 0) { distv[u] = 0; q.push(u); }
        else distv[u] = INT_MAX;
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (matchR[v] == 0) found = true;
            else if (distv[matchR[v]] == INT_MAX) {
                distv[matchR[v]] = distv[u] + 1;
                q.push(matchR[v]);
            }
        }
    }
    return found;
}

bool dfs(int u) {
    for (int v : adj[u]) {
        if (matchR[v] == 0 ||
            (distv[matchR[v]] == distv[u] + 1 && dfs(matchR[v]))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    distv[u] = INT_MAX;
    return false;
}

vector<vector<int> > g;
vector<int> dfn, low, stk, scc;
vector<char> ins, vis;
int tim, top, sc;

void tarjan(int u) {
    dfn[u] = low[u] = ++tim;
    stk[++top] = u;
    ins[u] = 1;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        sc++;
        while (true) {
            int x = stk[top--];
            ins[x] = 0;
            scc[x] = sc;
            if (x == u) break;
        }
    }
}

int main() {
    scanf("%d%d", &n, &m);
    adj.assign(n + 1, vector<int>());
    edges.reserve(m);
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        edges.push_back(make_pair(x, y));
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    colorBFS();

    matchL.assign(n + 1, 0);
    matchR.assign(n + 1, 0);
    distv.assign(n + 1, 0);
    while (bfs()) {
        for (int u = 1; u <= n; u++) {
            if (color[u] == 0 && matchL[u] == 0) dfs(u);
        }
    }

    g.assign(n + 1, vector<int>());
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i].first, v = edges[i].second;
        if (color[u] == 1) swap(u, v);
        if (matchL[u] == v) g[v].push_back(u);
        else g[u].push_back(v);
    }

    vis.assign(n + 1, 0);
    queue<int> q;
    for (int u = 1; u <= n; u++) {
        if (color[u] == 0 && matchL[u] == 0) { vis[u] = 1; q.push(u); }
        if (color[u] == 1 && matchR[u] == 0) { vis[u] = 1; q.push(u); }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (!vis[v]) { vis[v] = 1; q.push(v); }
        }
    }

    dfn.assign(n + 1, 0);
    low.assign(n + 1, 0);
    stk.assign(n + 1, 0);
    scc.assign(n + 1, 0);
    ins.assign(n + 1, 0);
    tim = top = sc = 0;
    for (int u = 1; u <= n; u++) if (!dfn[u]) tarjan(u);

    vector<pair<int, int> > ans;
    for (size_t i = 0; i < edges.size(); i++) {
        int u = edges[i].first, v = edges[i].second;
        if (color[u] == 1) swap(u, v);
        if (matchL[u] == v && !vis[u] && !vis[v] && scc[u] != scc[v]) {
            if (u > v) swap(u, v);
            ans.push_back(make_pair(u, v));
        }
    }
    sort(ans.begin(), ans.end());
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) {
        printf("%d %d\n", ans[i].first, ans[i].second);
    }
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
