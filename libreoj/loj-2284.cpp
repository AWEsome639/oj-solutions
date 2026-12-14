#include <bits/stdc++.h>
using namespace std;

int N, M;
vector<vector<int>> edges;
vector<vector<int>> outC; // i must leave before outC[i]
vector<int> inConst;       // remaining incoming constraints
vector<int> deg;
vector<bool> isFree, isRoot;

void dfs(int u, int par) {
    if (!outC[u].empty()) return; // a node with an outgoing constraint cannot be last
    isRoot[u] = true;
    for (int v : edges[u]) {
        if (v != par) dfs(v, u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    edges.assign(N+1, {});
    outC.assign(N+1, {});
    inConst.assign(N+1, 0);
    deg.assign(N+1, 0);
    for (int i = 1; i < N; i++) {
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
        edges[b].push_back(a);
        deg[a]++; deg[b]++;
    }
    for (int i = 0; i < M; i++) {
        int a, b;
        cin >> a >> b;
        outC[a].push_back(b);
        inConst[b]++;
    }

    queue<int> q;
    isFree.assign(N+1, false);
    for (int i = 1; i <= N; i++) {
        if (deg[i] <= 1 && inConst[i] == 0) {
            q.push(i);
            isFree[i] = true;
        }
    }

    vector<int> removed;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        removed.push_back(u);
        for (int e : edges[u]) {
            deg[e]--;
            if (deg[e] <= 1 && inConst[e] == 0 && !isFree[e]) {
                isFree[e] = true;
                q.push(e);
            }
        }
        for (int e : outC[u]) {
            inConst[e]--;
            if (deg[e] <= 1 && inConst[e] == 0 && !isFree[e]) {
                isFree[e] = true;
                q.push(e);
            }
        }
    }

    if ((int)removed.size() < N) {
        for (int i = 1; i <= N; i++) cout << 0 << "\n";
        return 0;
    }

    int root = removed.back();
    isRoot.assign(N+1, false);
    dfs(root, 0);
    for (int i = 1; i <= N; i++) cout << (isRoot[i] ? 1 : 0) << "\n";
    return 0;
}
