#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll INF = (1LL << 62);

struct Edge { int to, rev; ll cap; };
static int N, M;
static vector<vector<Edge> > g;
static vector<int> level_, ptr;

static void addEdge(int u, int v, ll cap) {
    Edge a = {v, (int)g[v].size(), cap};
    Edge b = {u, (int)g[u].size(), 0};
    g[u].push_back(a);
    g[v].push_back(b);
}
static bool bfs(int s, int t) {
    fill(level_.begin(), level_.end(), -1);
    queue<int> q;
    level_[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t i = 0; i < g[u].size(); i++) {
            const Edge& e = g[u][i];
            if (e.cap > 0 && level_[e.to] == -1) {
                level_[e.to] = level_[u] + 1;
                q.push(e.to);
            }
        }
    }
    return level_[t] != -1;
}
static ll dfs(int u, int t, ll pushed) {
    if (u == t || pushed == 0) return pushed;
    for (int& cid = ptr[u]; cid < (int)g[u].size(); cid++) {
        Edge& e = g[u][cid];
        if (e.cap <= 0 || level_[e.to] != level_[u] + 1) continue;
        ll tr = dfs(e.to, t, min(pushed, e.cap));
        if (tr == 0) continue;
        e.cap -= tr;
        g[e.to][e.rev].cap += tr;
        return tr;
    }
    return 0;
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    g.assign(N + 1, vector<Edge>());
    for (int i = 0; i < M; i++) {
        int a, b;
        ll c;
        scanf("%d %d %lld", &a, &b, &c);
        if (a == b) continue;
        addEdge(a, b, c);
        addEdge(b, a, c);
    }
    level_.resize(N + 1);
    ptr.resize(N + 1);
    ll flow = 0;
    while (bfs(1, N)) {
        fill(ptr.begin(), ptr.end(), 0);
        while (ll pushed = dfs(1, N, INF)) flow += pushed;
    }
    printf("%lld\n", flow);
    return 0;
}
