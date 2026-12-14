#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int n, m1, m2;
int dis[605][605];

int dfn[605], low[605], stk[605], bel[605], timer = 0, top = 0, scc = 0;
bool ins[605];
vector<int> g[605];

void tarjan(int x) {
    dfn[x] = low[x] = ++timer;
    stk[++top] = x; ins[x] = true;
    for (size_t e = 0; e < g[x].size(); e++) {
        int y = g[x][e];
        if (!dfn[y]) {
            tarjan(y);
            low[x] = min(low[x], low[y]);
        } else if (ins[y]) {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (low[x] == dfn[x]) {
        scc++;
        while (true) {
            int y = stk[top--]; ins[y] = false; bel[y] = scc;
            if (y == x) break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m1 >> m2;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) dis[i][j] = INF;
        dis[i][i] = 0;
    }
    for (int i = 0; i < m1; i++) {
        int a, b; cin >> a >> b;
        dis[a][b] = min(dis[a][b], 1);
        dis[b][a] = min(dis[b][a], -1);
    }
    for (int i = 0; i < m2; i++) {
        int c, d; cin >> c >> d;
        dis[d][c] = min(dis[d][c], 0);
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) {
            if (dis[i][k] >= INF) continue;
            for (int j = 1; j <= n; j++) {
                if (dis[k][j] >= INF) continue;
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    for (int i = 1; i <= n; i++) {
        if (dis[i][i] < 0) {
            cout << "NIE\n";
            return 0;
        }
    }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (i != j && dis[i][j] < INF) g[i].push_back(j);
    for (int i = 1; i <= n; i++) if (!dfn[i]) tarjan(i);

    vector<int> mx(scc + 1, -INF);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (bel[i] == bel[j])
                mx[bel[i]] = max(mx[bel[i]], dis[i][j]);
    long long ans = 0;
    for (int i = 1; i <= scc; i++) ans += mx[i] + 1;
    cout << ans << "\n";
    return 0;
}
// Time: O(n^3), Memory: O(n^2)
