#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> c;
vector<vector<pair<int,int>>> adj;
vector<long long> ans;
vector<bool> vis;
int compV, compE;

void collect(int u) {
    vis[u] = true;
    compV++;
    compE += (int)adj[u].size();
    for (auto &e : adj[u]) if (!vis[e.first]) collect(e.first);
}

long long dfs(int u, int parent, int pe) {
    vis[u] = true;
    long long childSum = 0;
    for (auto &e : adj[u]) {
        if (e.first == parent) continue;
        childSum += dfs(e.first, u, e.second);
    }
    if (pe != -1) {
        ans[pe] = 2LL * c[u] - childSum;
    }
    return 2LL * c[u] - childSum;
}

int main() {
    scanf("%d %d", &n, &m);
    c.resize(n + 1);
    adj.resize(n + 1);
    ans.assign(m, 0);
    vis.assign(n + 1, false);
    for (int i = 1; i <= n; i++) scanf("%lld", &c[i]);
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            compV = 0; compE = 0;
            collect(i);
            compE /= 2;
            if (compE != compV - 1) { printf("0\n"); return 0; }
        }
    }
    vis.assign(n + 1, false);
    for (int i = 1; i <= n; i++) {
        if (!vis[i]) {
            long long rootRes = dfs(i, -1, -1);
            if (rootRes != 0) { printf("0\n"); return 0; }
        }
    }
    for (int i = 0; i < m; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(n+m), Memory: O(n+m)
