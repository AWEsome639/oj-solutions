#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> adj;
vector<int> deg;

vector<int> bfs(int src) {
    vector<int> d(N + 1, -1);
    queue<int> q;
    d[src] = 0; q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (d[v] == -1) {
            d[v] = d[u] + 1; q.push(v);
        }
    }
    return d;
}

map<vector<int>, int> ids;

int encode(int u, int parent, const vector<char> &keep) {
    vector<int> ch;
    for (int v : adj[u]) {
        if (v == parent || !keep[v]) continue;
        ch.push_back(encode(v, u, keep));
    }
    sort(ch.begin(), ch.end());
    if (!ids.count(ch)) ids[ch] = (int)ids.size();
    return ids[ch];
}

int main() {
    scanf("%d %d", &N, &M);
    adj.assign(N + 1, {});
    deg.assign(N + 1, 0);
    vector<pair<int,int>> edges;
    for (int i = 0; i < M; i++) {
        int u, v; scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
        deg[u]++; deg[v]++;
        edges.push_back({u, v});
    }
    bool pureCycle = (M == N);
    for (int i = 1; i <= N; i++) if (deg[i] != 2) pureCycle = false;
    if (pureCycle) {
        printf(N % 2 == 0 ? "YES\n" : "NO\n");
        return 0;
    }

    // DFS to find a cycle
    vector<int> parent(N + 1, 0), depth(N + 1, 0);
    vector<char> vis(N + 1, 0);
    int cycU = -1, cycV = -1;
    // iterative DFS
    stack<pair<int,int>> st;
    st.push({1, 0});
    vis[1] = 1; parent[1] = 0;
    while (!st.empty() && cycU == -1) {
        int u = st.top().first, p = st.top().second;
        bool pushed = false;
        for (int v : adj[u]) {
            if (v == p) continue;
            if (!vis[v]) {
                vis[v] = 1; parent[v] = u; depth[v] = depth[u] + 1;
                st.push({v, u});
                pushed = true;
                break;
            } else if (depth[v] < depth[u]) {
                cycU = u; cycV = v;
                break;
            }
        }
        if (!pushed && cycU == -1) st.pop();
    }

    vector<char> inCycle(N + 1, 0);
    set<pair<int,int>> cycleEdges;
    if (cycU != -1) {
        int u = cycU;
        while (u != cycV) {
            inCycle[u] = 1;
            int p = parent[u];
            cycleEdges.insert({min(u,p), max(u,p)});
            u = p;
        }
        inCycle[cycV] = 1;
        cycleEdges.insert({min(cycU,cycV), max(cycU,cycV)});
    }

    // components after removing cycle edges
    vector<int> comp(N + 1, -1);
    int C = 0;
    for (int s = 1; s <= N; s++) {
        if (comp[s] != -1) continue;
        queue<int> q; q.push(s); comp[s] = C;
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int y : adj[x]) {
                if (comp[y] != -1) continue;
                if (cycleEdges.count({min(x,y), max(x,y)})) continue;
                comp[y] = C; q.push(y);
            }
        }
        C++;
    }

    int r1 = -1, r2 = -1;
    vector<vector<int>> cycByComp(C);
    for (int i = 1; i <= N; i++) if (inCycle[i]) cycByComp[comp[i]].push_back(i);
    for (int c = 0; c < C; c++) {
        if (cycByComp[c].size() == 2) {
            r1 = cycByComp[c][0]; r2 = cycByComp[c][1];
            break;
        }
    }
    if (r1 == -1) {
        // fallback: degree-1 pair
        vector<int> d1;
        for (int i = 1; i <= N; i++) if (deg[i] == 1) d1.push_back(i);
        if (d1.size() != 2) { printf("NO\n"); return 0; }
        r1 = d1[0]; r2 = d1[1];
    }

    vector<int> d1 = bfs(r1), d2 = bfs(r2);
    vector<char> keep(N + 1, 1);
    for (int i = 1; i <= N; i++) {
        if (d1[i] != -1 && d2[i] != -1 && d1[i] == d2[i]) keep[i] = 0;
    }
    // rebuild components among kept vertices
    fill(comp.begin(), comp.end(), -1);
    C = 0;
    for (int s = 1; s <= N; s++) {
        if (!keep[s] || comp[s] != -1) continue;
        queue<int> q; q.push(s); comp[s] = C;
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int y : adj[x]) if (keep[y] && comp[y] == -1) {
                comp[y] = C; q.push(y);
            }
        }
        C++;
    }
    if (C != 2) { printf("NO\n"); return 0; }
    if (comp[r1] == comp[r2]) { printf("NO\n"); return 0; }
    vector<int> vc(C, 0), ec(C, 0);
    for (int u = 1; u <= N; u++) if (keep[u]) vc[comp[u]]++;
    for (int u = 1; u <= N; u++) {
        if (!keep[u]) continue;
        for (int v : adj[u]) if (v > u && keep[v]) ec[comp[u]]++;
    }
    for (int c = 0; c < C; c++) {
        if (ec[c] != vc[c] - 1) { printf("NO\n"); return 0; }
    }
    int h1 = encode(r1, -1, keep);
    int h2 = encode(r2, -1, keep);
    printf(h1 == h2 ? "YES\n" : "NO\n");
    return 0;
}
// Time: O(N log N), Memory: O(N)
