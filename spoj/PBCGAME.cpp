#include <cstdio>
#include <cstring>

static const int MAXE = 400000;
static int head[1005], nxt[MAXE], to[MAXE], cap[MAXE], ecnt;

static void addEdge(int u, int v, int c) {
    to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

static int level[1005], it[1005], q[2005];

static bool bfs(int s, int t) {
    memset(level, -1, sizeof(level));
    int qh = 0, qt = 0;
    q[qt++] = s; level[s] = 0;
    while (qh < qt) {
        int u = q[qh++];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            if (cap[e] > 0 && level[to[e]] < 0) {
                level[to[e]] = level[u] + 1;
                q[qt++] = to[e];
            }
        }
    }
    return level[t] >= 0;
}

static int dfs(int u, int t, int f) {
    if (u == t) return f;
    for (int &e = it[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (cap[e] > 0 && level[v] == level[u] + 1) {
            int d = dfs(v, t, f < cap[e] ? f : cap[e]);
            if (d > 0) { cap[e] -= d; cap[e ^ 1] += d; return d; }
        }
    }
    return 0;
}

int main() {
    int N1, N2, N3;
    if (scanf("%d %d %d", &N1, &N2, &N3) != 3) return 0;
    int tot = N1 + N2 + N3;
    ecnt = 0;
    memset(head, -1, sizeof(head));
    static int cc[205];
    for (int i = 1; i <= N2; i++) scanf("%d", &cc[i]);
    int S = 0, T = 1;
    // node i: in = 2*i, out = 2*i+1
    for (int i = 1; i <= tot; i++) {
        int capacity;
        if (i <= N1) capacity = 1;
        else if (i <= N1 + N2) capacity = cc[i - N1];
        else capacity = 1;
        addEdge(2 * i, 2 * i + 1, capacity);
    }
    for (int i = 1; i <= N1 + N2; i++) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; j++) {
            int a;
            scanf("%d", &a);
            addEdge(2 * i + 1, 2 * a, 1000000);
        }
    }
    for (int i = 1; i <= N1; i++) addEdge(S, 2 * i, 1000000);
    for (int i = N1 + N2 + 1; i <= tot; i++) addEdge(2 * i + 1, T, 1000000);
    int flow = 0;
    while (bfs(S, T)) {
        for (int i = 0; i <= 2 * tot + 1; i++) it[i] = head[i];
        int f;
        while ((f = dfs(S, T, 1000000)) > 0) flow += f;
    }
    printf("%d\n", flow);
    return 0;
}
