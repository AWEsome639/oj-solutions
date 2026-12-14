#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<int>> adj;
vector<int> deg;
vector<bool> active;
vector<int> ord;
vector<vector<int>> laterNbr;

bool hasEdge(int u, int v) {
    return binary_search(adj[u].begin(), adj[u].end(), v);
}

int ansMax;

void dfs(vector<int> &cur, vector<int> C) {
    ansMax = max(ansMax, (int)cur.size());
    if ((int)cur.size() + (int)C.size() <= ansMax) return;
    for (int i = 0; i < (int)C.size(); i++) {
        int v = C[i];
        vector<int> nc;
        for (int w : C) {
            if (w == v) continue;
            if (hasEdge(v, w)) nc.push_back(w);
        }
        cur.push_back(v);
        dfs(cur, nc);
        cur.pop_back();
        C.erase(C.begin() + i);
        i--;
    }
}

int main() {
    scanf("%d %d", &n, &k);
    adj.assign(n, {});
    deg.assign(n, 0);
    for (int i = 0; i < n; i++) {
        int d; scanf("%d", &d);
        for (int j = 0; j < d; j++) {
            int x; scanf("%d", &x);
            adj[i].push_back(x);
        }
        sort(adj[i].begin(), adj[i].end());
        deg[i] = d;
    }
    active.assign(n, true);
    laterNbr.assign(n, {});
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    for (int i = 0; i < n; i++) pq.push({deg[i], i});
    while (!pq.empty()) {
        int d = pq.top().first, u = pq.top().second; pq.pop();
        if (!active[u] || d != deg[u]) continue;
        active[u] = false;
        ord.push_back(u);
        for (int v : adj[u]) {
            if (active[v]) {
                laterNbr[u].push_back(v);
                deg[v]--;
                pq.push({deg[v], v});
            }
        }
    }
    ansMax = 0;
    for (int u : ord) {
        vector<int> cur;
        cur.push_back(u);
        dfs(cur, laterNbr[u]);
    }
    printf("%d\n", ansMax);
    return 0;
}
// Time: O(2^k * (n + m) log n), Memory: O(n+m)
