#include <bits/stdc++.h>

static const int MAXN = 50005;

static std::vector<int> g[MAXN];

static void addEdge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
}

static int n, m;
static int dfn[MAXN], low[MAXN], fa[MAXN], ite[MAXN], dpv[MAXN];
static int ans = 0;
static int tim = 0;

static std::vector<int> cyc[MAXN];
static int chainBuf[MAXN];
static int arrBuf[2 * MAXN];
static int dqBuf[2 * MAXN];

/* Process one cycle whose top (highest DFS vertex) is u, w = deepest vertex
   of the cycle (the endpoint of the back edge w -> u). */
static void processCycle(int u, int w) {
    int L = 0;
    int x = w;
    while (x != u) { chainBuf[L++] = x; x = fa[x]; }
    int S = L + 1;                    /* number of vertices on the cycle */
    arrBuf[0] = dpv[u];
    for (int i = 1; i <= L; i++) arrBuf[i] = dpv[chainBuf[L - i]];

    int W = S / 2;                    /* half of the cycle, rounded down */
    int qh = 0, qt = 0;
    for (int j = 0; j < 2 * S; j++) {
        int lim = j - W;
        while (qh < qt && dqBuf[qh] < lim) qh++;
        if (qh < qt) {
            int i = dqBuf[qh];
            int cand = (arrBuf[i % S] - i) + arrBuf[j % S] + j;
            if (cand > ans) ans = cand;
        }
        int key = arrBuf[j % S] - j;
        while (qh < qt && arrBuf[dqBuf[qt - 1] % S] - dqBuf[qt - 1] <= key) qt--;
        dqBuf[qt++] = j;
    }

    for (int i = 1; i <= L; i++) {
        int d = i < S - i ? i : S - i;
        int v = chainBuf[L - i];
        if (dpv[v] + d > dpv[u]) dpv[u] = dpv[v] + d;
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int k;
        if (scanf("%d", &k) != 1) return 0;
        int prev = -1;
        for (int j = 0; j < k; j++) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            if (prev > 0 && prev != v) addEdge(prev, v);
            prev = v;
        }
    }
    for (int i = 1; i <= n; i++) ite[i] = 0;

    static int stk[MAXN];
    for (int r = 1; r <= n; r++) {
        if (dfn[r]) continue;
        int sp = 0;
        dfn[r] = low[r] = ++tim;
        fa[r] = 0;
        stk[sp++] = r;
        while (sp > 0) {
            int u = stk[sp - 1];
            if (ite[u] < (int)g[u].size()) {
                int v = g[u][ite[u]++];
                if (v == fa[u]) continue;
                if (!dfn[v]) {
                    fa[v] = u;
                    dfn[v] = low[v] = ++tim;
                    stk[sp++] = v;
                } else if (dfn[v] < dfn[u]) {
                    cyc[v].push_back(u);
                    if (dfn[v] < low[u]) low[u] = dfn[v];
                }
            } else {
                sp--;
                for (size_t q = 0; q < cyc[u].size(); q++) processCycle(u, cyc[u][q]);
                int p = fa[u];
                if (p) {
                    if (low[u] > dfn[p]) {
                        int cand = dpv[p] + dpv[u] + 1;
                        if (cand > ans) ans = cand;
                        if (dpv[u] + 1 > dpv[p]) dpv[p] = dpv[u] + 1;
                    }
                    if (low[u] < low[p]) low[p] = low[u];
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}
