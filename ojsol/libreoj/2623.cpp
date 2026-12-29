// LOJ 2623 「JSOI2008」魔兽地图 (DotR)
// 树形依赖背包。 f[u][j][c]: 子树 u 内留出 j 件 u 给父亲合成、花 c 金币时的最大力量。
#include <bits/stdc++.h>
using namespace std;

const int NEG = -1000000000;

struct Node {
    int power = 0;
    char type = 0;
    int cost = 0;   // B: 单价；A: 合成一件的最小金币（由下级汇总）
    int limit = 0;  // B: 数量上限；A: 可合成件数上限（由下级与预算汇总）
    vector<pair<int, int>> ch; // (下级种类, 需要个数)
};

int n, m;
Node nd[55];
int indeg[55];
vector<vector<vector<int>>> f; // f[u][j][c]

void dfs(int u) {
    if (nd[u].type == 'B') {
        nd[u].limit = min(nd[u].limit, m / nd[u].cost);
        f[u].assign(nd[u].limit + 1, vector<int>(m + 1, NEG));
        for (int t = 0; t <= nd[u].limit; ++t) {
            int c = t * nd[u].cost;
            for (int j = 0; j <= t; ++j) {
                f[u][j][c] = max(f[u][j][c], nd[u].power * (t - j));
            }
        }
        return;
    }

    int lim = INT_MAX;
    nd[u].cost = 0;
    for (auto &e : nd[u].ch) {
        int v = e.first, need = e.second;
        dfs(v);
        lim = min(lim, nd[v].limit / need);
        nd[u].cost += need * nd[v].cost;
    }
    if (nd[u].cost > 0) lim = min(lim, m / nd[u].cost);
    nd[u].limit = lim;

    f[u].assign(lim + 1, vector<int>(m + 1, NEG));
    for (int i = 0; i <= lim; ++i) { // 共合成 i 件 u
        vector<int> g(m + 1, NEG);
        g[0] = 0;
        for (auto &e : nd[u].ch) {
            int v = e.first, need = e.second;
            vector<int> nxt(m + 1, NEG);
            for (int c1 = 0; c1 <= m; ++c1) {
                if (g[c1] == NEG) continue;
                for (int c2 = 0; c1 + c2 <= m; ++c2) {
                    if (f[v][i * need][c2] == NEG) continue;
                    nxt[c1 + c2] = max(nxt[c1 + c2], g[c1] + f[v][i * need][c2]);
                }
            }
            g.swap(nxt);
        }
        for (int j = 0; j <= i; ++j) { // 留 j 件给父亲
            for (int c = 0; c <= m; ++c) {
                if (g[c] == NEG) continue;
                f[u][j][c] = max(f[u][j][c], g[c] + nd[u].power * (i - j));
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    f.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> nd[i].power >> nd[i].type;
        if (nd[i].type == 'B') {
            cin >> nd[i].cost >> nd[i].limit;
        } else {
            int c;
            cin >> c;
            for (int k = 0; k < c; ++k) {
                int x, y;
                cin >> x >> y;
                nd[i].ch.emplace_back(x, y);
                indeg[x]++;
            }
        }
    }

    vector<int> ans(m + 1, 0); // 根之间做总背包
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] != 0) continue;
        dfs(i);
        for (int c = m; c >= 0; --c) {
            for (int used = 0; used <= c; ++used) {
                if (f[i][0][used] == NEG) continue;
                ans[c] = max(ans[c], ans[c - used] + f[i][0][used]);
            }
        }
    }
    cout << ans[m] << '\n';
    return 0;
}
