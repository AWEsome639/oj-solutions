#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>

static const int MAXN = 1005;
static const int MAXM = 10005;
static const int INF = 1 << 29;

struct Dinic {
    struct Edge { int to, next, cap; };
    Edge e[MAXM * 2];
    int head[MAXN], tot, level[MAXN], iter[MAXN];
    void init(int n) {
        memset(head, -1, sizeof(int) * (n + 1));
        tot = 0;
    }
    void addEdge(int u, int v, int c) {
        e[tot] = (Edge){v, head[u], c}; head[u] = tot++;
        e[tot] = (Edge){u, head[v], 0}; head[v] = tot++;
    }
    bool bfs(int s, int t) {
        memset(level, -1, sizeof(int) * 1005);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int i = head[u]; i != -1; i = e[i].next) {
                if (e[i].cap > 0 && level[e[i].to] < 0) {
                    level[e[i].to] = level[u] + 1;
                    q.push(e[i].to);
                }
            }
        }
        return level[t] >= 0;
    }
    int dfs(int u, int t, int f) {
        if (u == t) return f;
        for (int &i = iter[u]; i != -1; i = e[i].next) {
            if (e[i].cap > 0 && level[e[i].to] == level[u] + 1) {
                int d = dfs(e[i].to, t, std::min(f, e[i].cap));
                if (d > 0) {
                    e[i].cap -= d;
                    e[i ^ 1].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
    int maxflow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            memcpy(iter, head, sizeof(int) * 1005);
            int f;
            while ((f = dfs(s, t, INF)) > 0) flow += f;
        }
        return flow;
    }
};

static const int MAXE2 = MAXM * 6;
struct MCMF {
    struct Edge { int to, next, cap, cost; };
    Edge e[MAXE2];
    int head[MAXN], tot, n;
    long long dis[MAXN];
    int pre[MAXN], pree[MAXN];
    bool inq[MAXN];
    void init(int n_, int baseEdgeCnt) {
        n = n_;
        int cap = baseEdgeCnt + 2 * MAXM + 5;
        if (cap > MAXE2) cap = MAXE2;
        memset(head, -1, sizeof(int) * (n + 1));
        tot = 0;
    }
    void addEdge(int u, int v, int c, int w) {
        e[tot] = (Edge){v, head[u], c, w}; head[u] = tot++;
        e[tot] = (Edge){u, head[v], 0, -w}; head[v] = tot++;
    }
    void spfa(int s) {
        for (int i = 1; i <= n; i++) { dis[i] = (long long)INF * 1000; inq[i] = false; pre[i] = -1; }
        std::queue<int> q;
        dis[s] = 0; inq[s] = true; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop(); inq[u] = false;
            for (int i = head[u]; i != -1; i = e[i].next) {
                if (e[i].cap > 0 && dis[e[i].to] > dis[u] + e[i].cost) {
                    dis[e[i].to] = dis[u] + e[i].cost;
                    pre[e[i].to] = u;
                    pree[e[i].to] = i;
                    if (!inq[e[i].to]) { inq[e[i].to] = true; q.push(e[i].to); }
                }
            }
        }
    }
    long long minCostFlow(int s, int t, int need) {
        long long cost = 0;
        while (need > 0) {
            spfa(s);
            if (dis[t] >= (long long)INF * 1000) break;
            int f = need;
            for (int v = t; v != s; v = pre[v]) f = std::min(f, e[pree[v]].cap);
            for (int v = t; v != s; v = pre[v]) {
                e[pree[v]].cap -= f;
                e[pree[v] ^ 1].cap += f;
            }
            cost += (long long)f * dis[t];
            need -= f;
        }
        return cost;
    }
};

static Dinic dinic;
static MCMF mcmf;
static int eu[MAXM], ev[MAXM], ec[MAXM], ew[MAXM];

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    dinic.init(n);
    for (int i = 1; i <= m; i++) {
        scanf("%d %d %d %d", &eu[i], &ev[i], &ec[i], &ew[i]);
        dinic.addEdge(eu[i], ev[i], ec[i]);
    }
    int flow = dinic.maxflow(1, n);

    // 残量网络：原边剩余容量 cost 0；扩容边 cost W
    mcmf.init(n, dinic.tot);
    for (int i = 0; i < dinic.tot; i += 2) {
        int u = dinic.e[i ^ 1].to, v = dinic.e[i].to;
        int rest = dinic.e[i].cap;      // 正向剩余
        int used = dinic.e[i ^ 1].cap;  // 反向（已流过的）
        if (rest > 0) mcmf.addEdge(u, v, rest, 0);
        if (used > 0) mcmf.addEdge(v, u, used, 0);
    }
    for (int i = 1; i <= m; i++) {
        mcmf.addEdge(eu[i], ev[i], k, ew[i]);
    }
    long long cost = 0;
    if (k > 0) cost = mcmf.minCostFlow(1, n, k);
    printf("%d %lld\n", flow, cost);
    return 0;
}
