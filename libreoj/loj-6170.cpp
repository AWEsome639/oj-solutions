#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 4005;

static int trChild[MAXN][26];
static int trCnt[MAXN];
static int trRank[MAXN];

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<vector<pair<int, char> > > adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        char c;
        scanf("%d %d %c", &u, &v, &c);
        adj[u].push_back(make_pair(v, c));
        adj[v].push_back(make_pair(u, c));
    }
    vector<vector<pair<int, int> > > qs(n + 1);
    for (int i = 0; i < q; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        qs[u].push_back(make_pair(v, i));
    }
    vector<long long> ans(q, 0);
    int *flat = &trChild[0][0];
    vector<int> usedCells;
    usedCells.reserve(n);
    vector<int> parent(n + 1), trieNode(n + 1), order, stk;
    order.reserve(n);
    stk.reserve(n);

    for (int s = 1; s <= n; s++) {
        if (qs[s].empty()) continue;
        int tot = 1;
        trCnt[1] = 0;
        order.clear();
        order.push_back(s);
        parent[s] = 0;
        trieNode[s] = 1;
        for (size_t i = 0; i < order.size(); i++) {
            int u = order[i];
            int t = trieNode[u];
            for (size_t j = 0; j < adj[u].size(); j++) {
                int v = adj[u][j].first;
                if (v == parent[u]) continue;
                parent[v] = u;
                int c = adj[u][j].second - 'a';
                int cell = t * 26 + c;
                if (flat[cell] == 0) {
                    flat[cell] = ++tot;
                    usedCells.push_back(cell);
                    trCnt[tot] = 0;
                }
                trieNode[v] = flat[cell];
                trCnt[trieNode[v]]++;
                order.push_back(v);
            }
        }
        stk.clear();
        stk.push_back(1);
        int total = 0;
        while (!stk.empty()) {
            int t = stk.back();
            stk.pop_back();
            trRank[t] = total;
            total += trCnt[t];
            for (int c = 25; c >= 0; c--) {
                int nx = trChild[t][c];
                if (nx != 0) stk.push_back(nx);
            }
        }
        for (size_t i = 0; i < qs[s].size(); i++) {
            int v = qs[s][i].first;
            ans[qs[s][i].second] = trRank[trieNode[v]];
        }
        for (size_t i = 0; i < usedCells.size(); i++) flat[usedCells[i]] = 0;
        usedCells.clear();
    }
    for (int i = 0; i < q; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(R * n * 26 + q) where R is number of distinct query starts (<= n), Memory: O(n + q)
