#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, f[N], p[N], c, fa[N][20], dfn[N], low[N], idx, st[N], tp;
int dep[N], in[N], q;

vector<int> g[N], h[N];
map<int, int> mp[N];

void tarjan(int x) {
    dfn[x] = low[x] = ++idx;
    st[++tp] = x;
    for (int v : g[x]) {
        if (!dfn[v]) {
            tarjan(v);
            low[x] = min(low[x], low[v]);
            if (low[v] == dfn[x]) {
                ++c;
                while ((st[tp + 1] ^ v)) {
                    h[c].push_back(st[tp]);
                    h[st[tp]].push_back(c);
                    --tp;
                }
                h[c].push_back(x);
                h[x].push_back(c);
            }
        } else {
            low[x] = min(low[x], dfn[v]);
        }
    }
}

void sou(int x, int y) {
    dep[x] = dep[y] + 1;
    fa[x][0] = y;
    for (int i = 1; i <= 19; i++)
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    f[x] = 1;
    for (int v : h[x]) {
        if (v == y) continue;
        sou(v, x);
        if (x <= n) {
            f[x] &= f[v];
        } else {
            f[x] &= mp[y][v] & f[v];
        }
    }
}

int ask(int x, int k) {
    for (int i = 0; i < 20; i++)
        if ((k >> i) & 1) x = fa[x][i];
    return x;
}

void dfs(int x, int y) {
    int cnt = 0;
    p[x] = 1;
    for (int v : h[x])
        if (v != y) cnt += f[v];
    for (int v : h[x])
        if (v != y && (x <= n || in[v] == (int)h[x].size() - 1) &&
            cnt - f[v] == (int)h[x].size() - 1 - (bool)y)
            dfs(v, x);
}

int main() {
    scanf("%d%d%d", &n, &m, &q);
    c = n;
    for (int i = 1, u, v; i <= m; i++) {
        scanf("%d%d", &u, &v);
        mp[u][v] = mp[v][u] = 1;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    tarjan(1);
    sou(1, 0);
    for (int i = 1; i <= n; i++) {
        for (int v : g[i]) {
            if (v > i) continue;
            if (fa[i][1] == v) {
                in[i]++;
            } else if (fa[v][1] == i) {
                in[v]++;
            } else {
                in[i]++;
                in[v]++;
            }
        }
    }
    dfs(1, 0);
    for (int i = 1; i <= n; i++) {
        if (f[i] && p[i]) {
            for (int j = 1; j <= q; j++) puts("Yes");
            return 0;
        }
    }
    while (q--) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (dep[y] < dep[x] || ask(y, dep[y] - dep[x]) != x)
            puts(p[x] ? "Yes" : "No");
        else
            puts(f[ask(y, dep[y] - dep[x] - 1)] ? "Yes" : "No");
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n+m)
