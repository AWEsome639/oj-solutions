#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<vector<pair<int, char> > > adj;
vector<vector<pair<int, int> > > qby;
vector<long long> curAns;
vector<long long> ans;

void dfs(int u, int p, int depth, long long cumS) {
    for (size_t i = 0; i < adj[u].size(); i++) {
        int x = adj[u][i].first;
        char lab = adj[u][i].second;
        if (x == p) continue;
        int S = 0;
        for (size_t j = 0; j < adj[u].size(); j++) {
            int z = adj[u][j].first;
            if (z != x && z != p && adj[u][j].second < lab) S++;
        }
        curAns[x] = (long long)depth + cumS + S;
        dfs(x, u, depth + 1, cumS + S);
    }
}

int main() {
    scanf("%d%d", &n, &q);
    adj.assign(n + 1, vector<pair<int, char> >());
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        char c;
        scanf("%d %d %c", &u, &v, &c);
        adj[u].push_back(make_pair(v, c));
        adj[v].push_back(make_pair(u, c));
    }
    qby.assign(n + 1, vector<pair<int, int> >());
    ans.assign(q, 0);
    for (int i = 0; i < q; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        qby[u].push_back(make_pair(v, i));
    }
    curAns.assign(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        if (qby[u].empty()) continue;
        dfs(u, -1, 0, 0);
        for (size_t i = 0; i < qby[u].size(); i++) {
            ans[qby[u][i].second] = curAns[qby[u][i].first];
        }
    }
    for (int i = 0; i < q; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(n^2), Memory: O(n+q)
