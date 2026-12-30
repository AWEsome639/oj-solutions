// LOJ 6197 「法克」
// DAG 最大反链：Dilworth 定理，最大反链 = 最小链覆盖 = n - 二分图最大匹配。
// 网络流建模复刻满分口径：S→左部 1，右部→T 1，原图边 u→v+n，Dinic 求最大流。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;
const int M = 2000005;
const ll INF = 1e18;

int n, m;
int nxt[M], to[M], h[N];
ll cap[M];
int ecnt = 1;

void add(int u, int v, ll w) {
    to[++ecnt] = v; cap[ecnt] = w; nxt[ecnt] = h[u]; h[u] = ecnt;
    to[++ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = h[v]; h[v] = ecnt;
}

int S, T;
queue<int> q;
int dis[N], cur[N];

bool bfs() {
    memset(dis, 0, sizeof(dis));
    while (!q.empty()) q.pop();
    q.push(S); dis[S] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = h[u]; i; i = nxt[i]) {
            int v = to[i];
            if (!dis[v] && cap[i] > 0) {
                q.push(v);
                dis[v] = dis[u] + 1;
            }
        }
    }
    return dis[T];
}

ll dfs(int u, ll f) {
    if (u == T || !f) return f;
    ll ret = 0;
    for (int &i = cur[u]; i; i = nxt[i]) {
        int v = to[i];
        ll d;
        if (cap[i] > 0 && dis[v] == dis[u] + 1 && (d = dfs(v, min(cap[i], f)))) {
            f -= d; ret += d;
            cap[i] -= d; cap[i ^ 1] += d;
            if (!f) return ret;
        }
    }
    return ret;
}

ll dinic() {
    ll ret = 0, x;
    while (bfs()) {
        memcpy(cur, h, sizeof(cur));
        while ((x = dfs(S, INF))) ret += x;
    }
    return ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    S = 0; T = 2 * n + 1;
    for (int i = 1; i <= n; ++i) {
        add(S, i, 1);
        add(i + n, T, 1);
        add(i + n, i, INF);
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v + n, INF);
    }
    cout << n - dinic() << '\n';
    return 0;
}
