#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int N;
vector<vector<int>> adj;
vector<pair<ll, ll>> P;
vector<int> ans;
vector<int> sz;

void decompose(vector<int> comp, vector<int> pts) {
    vector<char> inComp(N + 1, 0);
    for (int u : comp) inComp[u] = 1;

    int root = comp[0];
    vector<int> par(N + 1, -2);
    par[root] = -1;
    vector<int> order;
    vector<int> stk;
    stk.push_back(root);
    while (!stk.empty()) {
        int u = stk.back(); stk.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (inComp[v] && par[v] == -2) {
                par[v] = u;
                stk.push_back(v);
            }
        }
    }
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        sz[u] = 1;
        for (int v : adj[u]) if (par[v] == u) sz[u] += sz[v];
    }
    int total = (int)comp.size();

    int c = root;
    // root the binary tree at its entry node; angular blocks split its child subtrees

    int cPoint = pts[0];
    for (int i : pts) {
        if (P[i].second < P[cPoint].second ||
            (P[i].second == P[cPoint].second && P[i].first < P[cPoint].first))
            cPoint = i;
    }
    ans[cPoint] = c;

    vector<int> rem;
    for (int i : pts) if (i != cPoint) rem.push_back(i);

    vector<vector<int>> sides;
    for (int v : adj[c]) {
        if (!inComp[v]) continue;
        vector<int> side;
        vector<pair<int, int>> dfs;
        dfs.push_back({v, c});
        while (!dfs.empty()) {
            pair<int,int> cur = dfs.back(); dfs.pop_back();
            side.push_back(cur.first);
            for (int w : adj[cur.first]) {
                if (w != cur.second && inComp[w]) dfs.push_back({w, cur.first});
            }
        }
        sides.push_back(side);
    }

    sort(rem.begin(), rem.end(), [&](int a, int b) {
        ll ax = P[a].first - P[cPoint].first, ay = P[a].second - P[cPoint].second;
        ll bx = P[b].first - P[cPoint].first, by = P[b].second - P[cPoint].second;
        int ha = (ay > 0 || (ay == 0 && ax > 0)) ? 0 : 1;
        int hb = (by > 0 || (by == 0 && bx > 0)) ? 0 : 1;
        if (ha != hb) return ha < hb;
        ll cr = ax * by - ay * bx;
        return cr > 0;
    });

    int idx = 0;
    for (auto& side : sides) {
        vector<int> block(rem.begin() + idx, rem.begin() + idx + (int)side.size());
        idx += (int)side.size();
        decompose(side, block);
    }
}

int main() {
    scanf("%d", &N);
    adj.assign(N + 1, {});
    P.resize(N + 1);
    ans.resize(N + 1);
    sz.assign(N + 1, 0);
    for (int i = 1; i < N; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= N; ++i) scanf("%lld %lld", &P[i].first, &P[i].second);

    vector<int> comp, pts;
    for (int i = 1; i <= N; ++i) {
        comp.push_back(i);
        pts.push_back(i);
    }
    decompose(comp, pts);

    for (int i = 1; i <= N; ++i) printf("%d%c", ans[i], i == N ? '\n' : ' ');
    return 0;
}
// Time: O(N log^2 N), Memory: O(N)
