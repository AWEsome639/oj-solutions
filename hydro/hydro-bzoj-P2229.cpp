#include <bits/stdc++.h>
using namespace std;

/*
  bzoj-P2229 [ZJOI2011] Minimum Cut
  Undirected weighted graph (parallel edges allowed). Count unordered pairs
  (i,j), i<j, whose min cut value <= x, for every query x.

  Method: Gomory-Hu cut tree (Gusfield's simplification) with n-1 max flows,
  the min cut of a pair equals the minimum edge weight on the tree path.
  Then sort the n*(n-1)/2 values and binary search each query.
  Capacities: m <= 3000, c <= 1e6  =>  flow up to 3e9  =>  use long long.
*/

static const int MAXN = 155;
static const int MAXA = 6005;   /* 2*m arcs, m <= 3000 */

static int n;
static int head_[MAXN], nxt_[MAXA * 2], to_[MAXA * 2];
static long long cap_[MAXA * 2], base_[MAXA * 2];
static int ecnt;

static void initGraph(int n_) {
    n = n_;
    memset(head_, -1, sizeof(head_));
    ecnt = 0;
}
static void addEdge(int u, int v, long long c) {
    nxt_[ecnt] = head_[u]; to_[ecnt] = v; cap_[ecnt] = c; base_[ecnt] = c; head_[u] = ecnt++;
    nxt_[ecnt] = head_[v]; to_[ecnt] = u; cap_[ecnt] = c; base_[ecnt] = c; head_[v] = ecnt++;
}
static void resetCap() {
    memcpy(cap_, base_, sizeof(long long) * ecnt);
}

static int level_[MAXN], it_[MAXN], que_[MAXN];

static bool bfs(int s, int t) {
    for (int i = 0; i < n; i++) level_[i] = -1;
    int qh = 0, qt = 0;
    que_[qt++] = s; level_[s] = 0;
    while (qh < qt) {
        int u = que_[qh++];
        for (int i = head_[u]; i != -1; i = nxt_[i]) {
            int v = to_[i];
            if (cap_[i] > 0 && level_[v] < 0) { level_[v] = level_[u] + 1; que_[qt++] = v; }
        }
    }
    return level_[t] >= 0;
}
static long long dfsAug(int u, int t, long long f) {
    if (u == t) return f;
    for (int &i = it_[u]; i != -1; i = nxt_[i]) {
        int v = to_[i];
        if (cap_[i] > 0 && level_[v] == level_[u] + 1) {
            long long d = dfsAug(v, t, f < cap_[i] ? f : cap_[i]);
            if (d > 0) { cap_[i] -= d; cap_[i ^ 1] += d; return d; }
        }
    }
    return 0;
}
/* after return: level_[v] >= 0  <=>  v is on the source side of a min cut */
static long long maxflow(int s, int t) {
    resetCap();
    long long flow = 0;
    while (bfs(s, t)) {
        for (int i = 0; i < n; i++) it_[i] = head_[i];
        long long f;
        while ((f = dfsAug(s, t, LLONG_MAX)) > 0) flow += f;
    }
    return flow;
}

static int par_[MAXN];
static long long w_[MAXN];

static int thead_[MAXN], tnxt_[MAXN * 2], tto_[MAXN * 2];
static long long tw_[MAXN * 2];
static int tecnt;

static void buildTree() {
    tecnt = 0;
    for (int i = 0; i < n; i++) thead_[i] = -1;
    for (int i = 1; i < n; i++) {
        int u = i, v = par_[i]; long long w = w_[i];
        tnxt_[tecnt] = thead_[u]; tto_[tecnt] = v; tw_[tecnt] = w; thead_[u] = tecnt++;
        tnxt_[tecnt] = thead_[v]; tto_[tecnt] = u; tw_[tecnt] = w; thead_[v] = tecnt++;
    }
}

static long long vals_[MAXN * MAXN];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    bool printedAny = false;
    for (int tc = 0; tc < T; tc++) {
        int m;
        if (scanf("%d %d", &n, &m) != 2) return 0;
        initGraph(n);
        for (int i = 0; i < m; i++) {
            int u, v; long long c;
            if (scanf("%d %d %lld", &u, &v, &c) != 3) return 0;
            u--; v--;
            if (u == v) continue;
            addEdge(u, v, c);
        }
        int q;
        if (scanf("%d", &q) != 1) return 0;
        vector<long long> qs(q);
        for (int i = 0; i < q; i++) if (scanf("%lld", &qs[i]) != 1) return 0;

        int pairs = 0;
        if (n >= 2) {
            for (int i = 0; i < n; i++) par_[i] = 0;
            w_[0] = 0;
            for (int s = 1; s < n; s++) {
                int t = par_[s];
                w_[s] = maxflow(s, t);
                for (int i = s + 1; i < n; i++)
                    if (par_[i] == t && level_[i] >= 0) par_[i] = s;
            }
            buildTree();
            static long long mn_[MAXN];
            static int stk_[MAXN];
            for (int r = 0; r < n; r++) {
                for (int i = 0; i < n; i++) mn_[i] = -1;
                int sp = 0;
                mn_[r] = LLONG_MAX;
                stk_[sp++] = r;
                while (sp > 0) {
                    int u = stk_[--sp];
                    for (int e = thead_[u]; e != -1; e = tnxt_[e]) {
                        int v = tto_[e];
                        if (mn_[v] != -1) continue;
                        long long w = tw_[e];
                        mn_[v] = (mn_[u] < w ? mn_[u] : w);
                        stk_[sp++] = v;
                    }
                }
                for (int v = r + 1; v < n; v++) vals_[pairs++] = mn_[v];
            }
            sort(vals_, vals_ + pairs);
        }

        if (q > 0) {
            if (printedAny) printf("\n");
            for (int i = 0; i < q; i++) {
                long long c = 0;
                if (pairs > 0) c = (long long)(upper_bound(vals_, vals_ + pairs, qs[i]) - vals_);
                printf("%lld\n", c);
            }
            printedAny = true;
        }
    }
    return 0;
}
