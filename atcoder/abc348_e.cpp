#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> adj[100005];
long long c[100005], sub[100005], f[100005];
int par[100005], dep[100005];
int order[100005], ocnt;
void dfs(int u, int p, int d) {
    par[u] = p;
    dep[u] = d;
    sub[u] = c[u];
    order[ocnt++] = u;
    for (int v : adj[u]) if (v != p) dfs(v, u, d + 1);
}
int main() {
    scanf("%d", &n);
    for (int i = 0; i < n - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        adj[a].push_back(b); adj[b].push_back(a);
    }
    for (int i = 1; i <= n; i++) scanf("%lld", &c[i]);
    dfs(1, 0, 0);
    long long tot = 0;
    for (int i = 1; i <= n; i++) tot += c[i];
    for (int i = n - 1; i >= 1; i--) sub[par[order[i]]] += sub[order[i]];
    long long base = 0;
    for (int i = 1; i <= n; i++) base += c[i] * (long long)dep[i];
    long long best = base;
    f[1] = base;
    for (int k = 1; k < n; k++) {
        int u = order[k];
        f[u] = f[par[u]] + (tot - 2LL * sub[u]);
        if (f[u] < best) best = f[u];
    }
    printf("%lld\n", best);
    return 0;
}
