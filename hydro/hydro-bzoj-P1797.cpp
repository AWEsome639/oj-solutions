// BZOJ 1797 [Ahoi2009] Mincut
// For every edge: (1) is it inside SOME minimum s-t cut? (2) is it inside EVERY one?
//
// Theory:
//   Let f be a maximum flow and consider the residual graph Gf (edges with rest cap > 0).
//   A set X separates s from t, so cap(X) >= maxflow. Minimal separating sets are exactly
//   the boundary sets d(S) with cap(d(S)) = maxflow, hence enumerating cuts is enough.
//   Standard characterisation:
//     edge e = (u -> v) saturated (rest cap == 0)
//       lies in SOME minimum cut  <=> u and v are in DIFFERENT SCCs of Gf
//       lies in EVERY minimum cut <=> u is in the SCC of s AND v is in the SCC of t
//   Proof sketch: contract SCCs, Gf becomes a DAG, every minimum cut sits on a "closed"
//   vertex set; an edge can be cut iff it crosses some closed set, which happens iff it
//   is saturated and its ends are separately contractible; it must be cut iff every
//   closed set separates its ends, i.e. s-side absorbs u and t-side absorbs v.
//
// Implementation: Dinic (long long capacities, sum may reach 6e9 so int overflows),
// then Tarjan SCC over the residual graph.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;

static const int MAXN = 4005;      // n <= 4000
static const int MAXM = 60005;     // m <= 60000

int n, m, S, T;

int head[MAXN], nxt[2 * MAXM], to[2 * MAXM];
ll cap[2 * MAXM];
int ecnt;

int eu[MAXM], ev[MAXM];            // original endpoints, 0-based edge id

static inline void addEdge(int u, int v, ll c) {
    int a = ecnt++, b = ecnt++;
    to[a] = v; cap[a] = c; nxt[a] = head[u];
    to[b] = u; cap[b] = 0; nxt[b] = head[v];
    head[u] = a;
    head[v] = b;
}

int level_[MAXN], iter_[MAXN], q_[MAXN];

static bool bfs() {
    memset(level_, -1, sizeof(int) * (n + 1));
    int qh = 0, qt = 0;
    level_[S] = 0;
    q_[qt++] = S;
    while (qh < qt) {
        int u = q_[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            if (cap[e] > 0 && level_[to[e]] < 0) {
                level_[to[e]] = level_[u] + 1;
                q_[qt++] = to[e];
            }
        }
    }
    return level_[T] >= 0;
}

static ll dfs(int u, ll f) {
    if (u == T) return f;
    for (int &e = iter_[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (cap[e] > 0 && level_[v] == level_[u] + 1) {
            ll d = dfs(v, min(f, cap[e]));
            if (d > 0) {
                cap[e] -= d;
                cap[e ^ 1] += d;
                return d;
            }
        }
    }
    return 0;
}

static ll maxflow() {
    ll flow = 0;
    while (bfs()) {
        for (int i = 0; i <= n; i++) iter_[i] = head[i];
        ll f;
        while ((f = dfs(S, (ll)4e18)) > 0) flow += f;
    }
    return flow;
}

// ---- Tarjan SCC over the residual graph -------------------------------
int dfn[MAXN], low[MAXN], stk_[MAXN], sccId[MAXN];
bool onStk[MAXN];
int timer_, top_, sccCnt;

static void tarjan(int u) {
    dfn[u] = low[u] = ++timer_;
    stk_[top_++] = u;
    onStk[u] = true;
    for (int e = head[u]; e != -1; e = nxt[e]) {
        if (cap[e] <= 0) continue;          // residual graph only
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v);
            if (low[v] < low[u]) low[u] = low[v];
        } else if (onStk[v]) {
            if (dfn[v] < low[u]) low[u] = dfn[v];
        }
    }
    if (low[u] == dfn[u]) {
        ++sccCnt;
        for (;;) {
            int w = stk_[--top_];
            onStk[w] = false;
            sccId[w] = sccCnt;
            if (w == u) break;
        }
    }
}

int main() {
    if (scanf("%d %d %d %d", &n, &m, &S, &T) != 4) return 0;

    memset(head, -1, sizeof(int) * (n + 1));
    ecnt = 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        ll c;
        if (scanf("%d %d %lld", &u, &v, &c) != 3) return 0;
        eu[i] = u;
        ev[i] = v;
        addEdge(u, v, c);
    }

    if (S == T) {
        // s cannot be separated from itself; no cut exists at all.
        for (int i = 0; i < m; i++) printf("0 0\n");
        return 0;
    }

    maxflow();

    timer_ = top_ = sccCnt = 0;
    memset(dfn, 0, sizeof(int) * (n + 1));
    memset(onStk, 0, sizeof(bool) * (n + 1));
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);

    int sid = sccId[S], tid = sccId[T];
    for (int i = 0; i < m; i++) {
        int a = 2 * i;
        int ans1 = 0, ans2 = 0;
        if (cap[a] == 0) {                       // saturated
            int su = sccId[eu[i]], sv = sccId[ev[i]];
            if (su != sv) ans1 = 1;
            if (su == sid && sv == tid) ans2 = 1;
        }
        printf("%d %d\n", ans1, ans2);
    }
    return 0;
}
