#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/*
  bzoj-P3218  a + b Problem
  ---------------------------------------------------------------
  min cut (maximum closure):

    i on the source side  <=>  square i is painted black
    i on the sink   side  <=>  square i is painted white
    answer = sum(b_i + w_i) - mincut

    S -> i   cap b_i   : cut  <=>  i is white  (lose b_i)
    i -> T   cap w_i   : cut  <=>  i is black  (lose w_i)
    i -> i'  cap p_i   : pays the "strange square" penalty p_i
    i' -> j  (INF)     : for every j < i with a_j in [l_i, r_i]

  The set of edges "i' -> every j < i with a_j in [l_i, r_i]" is
  materialised by a persistent segment tree over the compressed
  coordinates of a[], with one version per prefix of the index order:
    - every created tree node has INF edges to its children,
    - a new leaf has an INF edge to the point node j and to the old
      leaf of the same value (so that all earlier equal values stay
      reachable),
    - the query [l_i, r_i] on version i-1 emits INF edges from i' to
      the O(log K) canonical nodes of the range.
  Size: O(n log K) nodes and edges, O(n) vertices for the points.
  Max flow by highest-label push-relabel with the gap heuristic.

  n <= 5000, maxA <= 1e9, maxV <= 2e5, maxP <= 3e5
  ---------------------------------------------------------------
*/

#define MAXN 5005
#define MAXV 100005
#define MAXA 700005

static int n, K;
static int aa[MAXN], bb[MAXN], ww[MAXN], lb[MAXN], rb[MAXN], pp[MAXN];
static int xs[3 * MAXN];

static int hd[MAXV], lc[MAXV], rc[MAXV];
static int to[MAXA], nxt[MAXA];
static ll cap[MAXA];
static int ecnt;
static int que[MAXV];
static int tot;

static const ll BIG = (ll)4e12;

static inline void addE(int u, int v, ll c) {
    to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = hd[u]; hd[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = hd[v]; hd[v] = ecnt++;
}

/* persistent segment tree: insert point "pid" at coordinate "pos" */
static int ins(int prev, int l, int r, int pos, int pid) {
    int cur = ++tot;
    lc[cur] = lc[prev];
    rc[cur] = rc[prev];
    if (l == r) {
        if (prev) addE(cur, prev, BIG);       /* earlier points with the same value */
        addE(cur, pid, BIG);
        return cur;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = ins(lc[prev], l, mid, pos, pid);
    else rc[cur] = ins(rc[prev], mid + 1, r, pos, pid);
    if (lc[cur]) addE(cur, lc[cur], BIG);
    if (rc[cur]) addE(cur, rc[cur], BIG);
    return cur;
}

/* emit INF edges from x to the canonical nodes of [ql, qr] */
static void qry(int x, int node, int l, int r, int ql, int qr) {
    if (!node || qr < l || r < ql) return;
    if (ql <= l && r <= qr) { addE(x, node, BIG); return; }
    int mid = (l + r) >> 1;
    qry(x, lc[node], l, mid, ql, qr);
    qry(x, rc[node], mid + 1, r, ql, qr);
}

/* ---------- highest label push relabel, gap heuristic ---------- */
static ll exc[MAXV];
static int lbl[MAXV], cur2[MAXV], bnext[MAXV];
static int degc[2 * MAXV + 4], bhead[2 * MAXV + 4];

static ll maxflow(int s, int t) {
    int N = tot;
    int UNR = 2 * N + 2;
    for (int i = 0; i <= N; i++) { lbl[i] = UNR; exc[i] = 0; cur2[i] = hd[i]; }
    for (int i = 0; i <= UNR; i++) { degc[i] = 0; bhead[i] = -1; }

    int qh = 0, qt = 0;
    lbl[t] = 0; degc[0] = 1; que[qt++] = t;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = hd[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (cap[e ^ 1] > 0 && lbl[v] == UNR) {
                lbl[v] = lbl[u] + 1; degc[lbl[v]]++; que[qt++] = v;
            }
        }
    }
    lbl[s] = N; degc[N]++;

    int maxl = 0;
    for (int e = hd[s]; e != -1; e = nxt[e]) {
        ll c = cap[e];
        if (c <= 0) continue;
        int v = to[e];
        cap[e] = 0; cap[e ^ 1] += c;
        exc[v] += c; exc[s] -= c;
        if (v != s && v != t && lbl[v] < UNR) {
            int L = lbl[v];
            bnext[v] = bhead[L]; bhead[L] = v;
            if (L > maxl) maxl = L;
        }
    }

    while (maxl >= 0) {
        if (bhead[maxl] < 0) { maxl--; continue; }
        int u = bhead[maxl];
        bhead[maxl] = bnext[u];
        if (exc[u] <= 0 || lbl[u] != maxl) continue;
        while (exc[u] > 0) {
            int e = cur2[u];
            if (e == -1) {
                int old = lbl[u];
                int mn = UNR;
                for (int f = hd[u]; f != -1; f = nxt[f])
                    if (cap[f] > 0 && lbl[to[f]] < mn) mn = lbl[to[f]];
                degc[old]--;
                lbl[u] = (mn >= UNR) ? UNR : mn + 1;
                if (lbl[u] < UNR) degc[lbl[u]]++;
                if (degc[old] == 0) {
                    for (int v = 0; v <= N; v++)
                        if (v != s && v != t && lbl[v] > old && lbl[v] < UNR) {
                            degc[lbl[v]]--; lbl[v] = UNR;
                        }
                }
                if (lbl[u] >= UNR) break;
                cur2[u] = hd[u];
                if (lbl[u] > maxl) maxl = lbl[u];
                continue;
            }
            int v = to[e];
            if (cap[e] > 0 && lbl[v] + 1 == lbl[u]) {
                ll g = exc[u] < cap[e] ? exc[u] : cap[e];
                cap[e] -= g; cap[e ^ 1] += g;
                exc[u] -= g;
                if (exc[v] == 0 && v != s && v != t && lbl[v] < UNR) {
                    int L = lbl[v];
                    bnext[v] = bhead[L]; bhead[L] = v;
                    if (L > maxl) maxl = L;
                }
                exc[v] += g;
                if (exc[u] == 0) break;
            } else {
                cur2[u] = nxt[e];
            }
        }
    }
    return exc[t];
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) { printf("0\n"); return 0; }
    if (n > MAXN - 5) return 0;
    int cnt = 0;
    ll sum = 0;
    for (int i = 1; i <= n; i++) {
        if (scanf("%d %d %d %d %d %d", &aa[i], &bb[i], &ww[i], &lb[i], &rb[i], &pp[i]) != 6) return 0;
        sum += (ll)bb[i] + (ll)ww[i];
        xs[cnt++] = aa[i];
        xs[cnt++] = lb[i];
        xs[cnt++] = rb[i];
    }
    sort(xs, xs + cnt);
    K = (int)(unique(xs, xs + cnt) - xs);
    if (K < 1) K = 1;

    for (int i = 0; i < MAXV; i++) hd[i] = -1;
    ecnt = 0;
    tot = 2 * n;

    int root = 0;
    for (int i = 1; i <= n; i++) {
        int ql = (int)(lower_bound(xs, xs + K, lb[i]) - xs);
        int qr = (int)(upper_bound(xs, xs + K, rb[i]) - xs) - 1;
        if (ql <= qr && root) qry(n + i, root, 0, K - 1, ql, qr);
        int p = (int)(lower_bound(xs, xs + K, aa[i]) - xs);
        root = ins(root, 0, K - 1, p, i);
    }

    int S = ++tot, T = ++tot;
    for (int i = 1; i <= n; i++) {
        addE(S, i, (ll)bb[i]);
        addE(i, T, (ll)ww[i]);
        addE(i, n + i, (ll)pp[i]);
    }

    ll flow = maxflow(S, T);
    printf("%lld\n", sum - flow);
    return 0;
}
