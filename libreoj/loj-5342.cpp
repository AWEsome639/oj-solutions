#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int MAXM = 1000005;

int n, m;
int head[MAXN], to[MAXM], nxt[MAXM], ecnt;
int dfn[MAXN], low[MAXN], sz[MAXN], dfc;
long long ans[MAXN];

void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

void dfs(int u, int fa) {
    dfn[u] = low[u] = ++dfc;
    sz[u] = 1;
    vector<long long> comp;
    for (int e = head[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        if (!dfn[v]) {
            dfs(v, u);
            sz[u] += sz[v];
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) comp.push_back(sz[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    long long rest = n - 1;
    long long sumSq = 0;
    for (long long s : comp) {
        rest -= s;
        sumSq += s * s;
    }
    long long sumSqAll = sumSq + rest * rest;
    long long other = n - 1;
    long long cross = (other * other - sumSqAll) / 2;
    ans[u] = 2LL * (other + cross);
}

int main() {
    memset(head, -1, sizeof(head));
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        addEdge(a, b);
        addEdge(b, a);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; i++) printf("%lld\n", ans[i]);
    return 0;
}
// Time: O(n + m), Memory: O(n + m)
