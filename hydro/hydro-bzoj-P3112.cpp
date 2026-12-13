#include <bits/stdc++.h>
using namespace std;

/* bzoj-P3112 [ZJOI2013] Defense Line (defend zhanxian)
   Primal LP:   min sum c_i x_i  s.t.  sum_{i in [l_j,r_j]} x_i >= d_j, x >= 0.
   The constraint matrix has consecutive ones in each row => totally unimodular,
   so the LP optimum equals the integer optimum.
   Dual:        max sum d_j y_j  s.t.  sum_{j covering i} y_j <= c_i, y >= 0.
   Take differences of consecutive dual constraints with slacks s_i >= 0:
       sum_{j: l_j = i} y_j - sum_{j: r_j+1 = i} y_j + s_i - s_{i-1} = c_i - c_{i-1}
   which is flow conservation on nodes 1..n+1 with balance b_i = c_i - c_{i-1}
   (c_0 = c_{n+1} = 0), arcs  l_j -> r_j+1  carrying y_j with cost -d_j,
   and slack arcs i -> i+1 with cost 0.  Supply/demand is routed with a super
   source/sink; answer = -(min cost).  All original arcs have infinite capacity,
   so at most 2(n+1) augmentations are needed. */

static unsigned char *g_buf;
static size_t g_len, g_pos;

static void readAll(void) {
    size_t cap = 1 << 16;
    g_buf = (unsigned char *)malloc(cap);
    g_len = 0;
    for (;;) {
        if (g_len == cap) { cap <<= 1; g_buf = (unsigned char *)realloc(g_buf, cap); }
        size_t r = fread(g_buf + g_len, 1, cap - g_len, stdin);
        if (!r) break;
        g_len += r;
    }
    g_pos = 0;
}

static int nextInt(void) {
    while (g_pos < g_len && (g_buf[g_pos] < '0' || g_buf[g_pos] > '9') && g_buf[g_pos] != '-') g_pos++;
    int sign = 1;
    if (g_pos < g_len && g_buf[g_pos] == '-') { sign = -1; g_pos++; }
    int x = 0;
    while (g_pos < g_len && g_buf[g_pos] >= '0' && g_buf[g_pos] <= '9') {
        x = x * 10 + (int)(g_buf[g_pos] - '0');
        g_pos++;
    }
    return sign * x;
}

#define MAXV 1006
#define MAXE 60000

static int head[MAXV], eto[MAXE], enxt[MAXE], ecap[MAXE], ecnt;
static long long ecost[MAXE];

static void addEdge(int u, int v, int cap, long long cost) {
    eto[ecnt] = v; ecap[ecnt] = cap; ecost[ecnt] = cost; enxt[ecnt] = head[u]; head[u] = ecnt++;
    eto[ecnt] = u; ecap[ecnt] = 0;   ecost[ecnt] = -cost; enxt[ecnt] = head[v]; head[v] = ecnt++;
}

static long long dist[MAXV];
static long long pot[MAXV];
static int pe[MAXV];
static int done[MAXV];

/* binary heap keyed by dist */
static int hnode[MAXV];
static long long hkey[MAXV];
static int hpos[MAXV];
static int hsize;

static inline void heapSwap(int i, int j) {
    int tn = hnode[i]; long long tk = hkey[i];
    hnode[i] = hnode[j]; hkey[i] = hkey[j]; hpos[hnode[i]] = i;
    hnode[j] = tn; hkey[j] = tk; hpos[tn] = j;
}

static void heapUp(int i) {
    while (i > 0) {
        int p = (i - 1) >> 1;
        if (hkey[p] <= hkey[i]) break;
        heapSwap(p, i);
        i = p;
    }
}

static void heapDown(int i) {
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < hsize && hkey[l] < hkey[m]) m = l;
        if (r < hsize && hkey[r] < hkey[m]) m = r;
        if (m == i) break;
        heapSwap(m, i);
        i = m;
    }
}

static void heapPush(int v) {
    int i = hsize++;
    hnode[i] = v;
    hkey[i] = dist[v];
    hpos[v] = i;
    heapUp(i);
}

static void heapDecrease(int v) {
    int i = hpos[v];
    hkey[i] = dist[v];
    heapUp(i);
}

static int heapPop(void) {
    int u = hnode[0];
    hsize--;
    if (hsize > 0) {
        hnode[0] = hnode[hsize];
        hkey[0] = hkey[hsize];
        hpos[hnode[0]] = 0;
        heapDown(0);
    }
    hpos[u] = -1;
    return u;
}

#define DISTINF ((long long)4e18)

/* one Dijkstra on reduced costs; returns false when TT is unreachable */
static bool dijkstra(int s, int t, int V) {
    for (int i = 0; i <= V; i++) { dist[i] = DISTINF; pe[i] = -1; done[i] = 0; hpos[i] = -1; }
    hsize = 0;
    dist[s] = 0;
    heapPush(s);
    while (hsize > 0) {
        int u = heapPop();
        if (done[u]) continue;
        done[u] = 1;
        for (int e = head[u]; e != -1; e = enxt[e]) {
            if (ecap[e] <= 0) continue;
            int v = eto[e];
            if (done[v]) continue;
            long long w = ecost[e] + pot[u] - pot[v];
            long long nd = dist[u] + w;
            if (nd < dist[v]) {
                dist[v] = nd;
                pe[v] = e;
                if (hpos[v] < 0) heapPush(v); else heapDecrease(v);
            }
        }
    }
    return dist[t] < DISTINF;
}

int main(void) {
    readAll();
    int n = nextInt();
    int m = nextInt();
    if (n <= 0) { return 0; }

    static int c[MAXV];
    for (int i = 1; i <= n; i++) c[i] = nextInt();
    c[0] = 0;
    c[n + 1] = 0;

    int SS = n + 2, TT = n + 3, V = n + 3;
    for (int i = 0; i <= V; i++) head[i] = -1;
    ecnt = 0;

    const int INF = 2000000000;

    /* slack arcs i -> i+1 */
    for (int i = 1; i <= n; i++) addEdge(i, i + 1, INF, 0);

    /* supply / demand arcs from balances */
    int totalFlow = 0;
    for (int i = 1; i <= n + 1; i++) {
        long long b = (long long)c[i] - (long long)c[i - 1];
        if (b > 0) { addEdge(SS, i, (int)b, 0); totalFlow += (int)b; }
        else if (b < 0) addEdge(i, TT, (int)(-b), 0);
    }

    /* interval arcs l -> r+1 with cost -d */
    for (int j = 0; j < m; j++) {
        int l = nextInt(), r = nextInt(), d = nextInt();
        addEdge(l, r + 1, INF, -(long long)d);
    }

    /* initial feasible potentials: virtual source with zero-cost edges to every
       node, one relaxation pass in topological order (SS, 1..n+1, TT). */
    for (int i = 0; i <= V; i++) pot[i] = 0;
    {
        int order[MAXV], oc = 0;
        order[oc++] = SS;
        for (int i = 1; i <= n + 1; i++) order[oc++] = i;
        order[oc++] = TT;
        for (int k = 0; k < oc; k++) {
            int u = order[k];
            for (int e = head[u]; e != -1; e = enxt[e]) {
                if (ecap[e] <= 0) continue;
                int v = eto[e];
                long long nd = pot[u] + ecost[e];
                if (nd < pot[v]) pot[v] = nd;
            }
        }
    }

    long long minCost = 0;
    int pushed = 0;
    while (pushed < totalFlow && dijkstra(SS, TT, V)) {
        for (int i = 0; i <= V; i++) if (dist[i] < DISTINF) pot[i] += dist[i];
        int f = totalFlow - pushed;
        for (int v = TT; v != SS; v = eto[pe[v] ^ 1]) {
            int e = pe[v];
            if (ecap[e] < f) f = ecap[e];
        }
        for (int v = TT; v != SS; v = eto[pe[v] ^ 1]) {
            int e = pe[v];
            ecap[e] -= f;
            ecap[e ^ 1] += f;
            minCost += (long long)f * ecost[e];
        }
        pushed += f;
    }

    printf("%lld\n", -minCost);
    return 0;
}
