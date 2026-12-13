/*
 * bzoj-P2055 / 80 ren huan you shi jie   (Hydro id=1605, difficulty 5, 1000ms / 256MiB)
 *
 * Model: M people; each person walks a strictly increasing sequence of
 * countries (the sequence may be empty, the statement allows 0 <= k <= N).
 * Country i must be visited by exactly V[i] people.
 * A person may fly from i to j (i < j) only if that flight exists in the
 * input; cost = ticket price.  Minimise the total ticket cost.
 *
 * Graph (min-cost feasible flow with lower bounds):
 *   IN(i)  -> OUT(i) : lower = upper = V[i]      (country i visited exactly V[i] times)
 *   S      -> IN(i)  : cap inf, cost 0           (somebody starts at country i)
 *   OUT(i) -> T      : cap inf, cost 0           (somebody ends at country i)
 *   OUT(i) -> IN(j)  : i < j, flight exists, cap inf, cost price(i,j)
 *   T      -> S      : lower = upper = M         (exactly M routes)
 * Convert lower bounds to demands, then min-cost max-flow SS -> TT.
 * The flow is feasible iff SS->TT saturates every demand; the total cost of
 * that flow is the answer (all lower-bound edges have cost 0).
 *
 * Note: if sum(V) <= M every visit can be its own one-country route, so the
 * answer is 0 (also covers sum(V) == M, where all routes are singletons).
 */
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MAXN = 105;
static const ll INFLL = (ll)4e18;
static const int INFCAP = 1000000000;

int n, m;
int V[MAXN];
int C[MAXN][MAXN]; /* -1 = no such flight */

/* ---------------- min-cost max-flow (Dijkstra + potentials) ---------------- */
static const int MAXV = 4 * MAXN + 16;
static const int MAXE = 120000;

int head[MAXV], ecnt;
int eto[MAXE], enxt[MAXE], ecap[MAXE];
ll ecost[MAXE];

ll h[MAXV];
ll dist[MAXV];
int preE[MAXV];

void initGraph() {
    memset(head, -1, sizeof(head));
    ecnt = 0;
}

void addEdge(int u, int v, int cap, ll cost) {
    eto[ecnt] = v; ecap[ecnt] = cap; ecost[ecnt] = cost; enxt[ecnt] = head[u]; head[u] = ecnt++;
    eto[ecnt] = u; ecap[ecnt] = 0;   ecost[ecnt] = -cost; enxt[ecnt] = head[v]; head[v] = ecnt++;
}

ll mcmf(int s, int t, int nodeN, ll &costAcc) {
    ll flow = 0;
    costAcc = 0;
    for (int i = 0; i < nodeN; i++) h[i] = 0;
    while (true) {
        for (int i = 0; i < nodeN; i++) { dist[i] = INFLL; preE[i] = -1; }
        dist[s] = 0;
        priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
        pq.push(make_pair((ll)0, s));
        while (!pq.empty()) {
            pair<ll, int> cur = pq.top(); pq.pop();
            int u = cur.second;
            if (cur.first > dist[u]) continue;
            for (int e = head[u]; e != -1; e = enxt[e]) {
                if (ecap[e] <= 0) continue;
                int v = eto[e];
                ll nd = dist[u] + ecost[e] + h[u] - h[v];
                if (nd < dist[v]) {
                    dist[v] = nd;
                    preE[v] = e;
                    pq.push(make_pair(nd, v));
                }
            }
        }
        if (dist[t] >= INFLL / 2) break;
        for (int i = 0; i < nodeN; i++) if (dist[i] < INFLL / 2) h[i] += dist[i];
        int add = INFCAP;
        for (int v = t; v != s; ) {
            int e = preE[v];
            if (add > ecap[e]) add = ecap[e];
            v = eto[e ^ 1];
        }
        for (int v = t; v != s; ) {
            int e = preE[v];
            ecap[e] -= add;
            ecap[e ^ 1] += add;
            v = eto[e ^ 1];
        }
        flow += add;
        costAcc += (ll)add * h[t];
    }
    return flow;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++) scanf("%d", &V[i]);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) C[i][j] = -1;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int x;
            if (scanf("%d", &x) != 1) x = -1;
            C[i][j] = x;
        }
    }

    long long sumV = 0;
    for (int i = 0; i < n; i++) sumV += V[i];
    if (sumV <= (long long)m) { printf("0\n"); return 0; }

    int S = 0, T = 1;
    int inId = 2, outId = 2 + n;
    int SS = 2 + 2 * n, TT = 3 + 2 * n;
    int nodeN = 4 + 2 * n;
    initGraph();

    /* d[v] = sum(lower bounds of edges into v) - sum(lower bounds of edges out of v) */
    static ll d[MAXV];
    for (int i = 0; i < nodeN; i++) d[i] = 0;

    for (int i = 0; i < n; i++) {          /* IN(i) -> OUT(i), lower = upper = V[i] */
        d[inId + i] -= V[i];
        d[outId + i] += V[i];
    }
    d[S] += m;                             /* T -> S, lower = upper = M */
    d[T] -= m;

    for (int i = 0; i < n; i++) {
        addEdge(S, inId + i, INFCAP, 0);          /* start a route at i */
        addEdge(outId + i, T, INFCAP, 0);         /* end a route at i */
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (C[i][j] >= 0) addEdge(outId + i, inId + j, INFCAP, (ll)C[i][j]);

    ll need = 0;
    for (int v = 0; v < nodeN; v++) {
        if (d[v] > 0) { addEdge(SS, v, (int)d[v], 0); need += d[v]; }
        else if (d[v] < 0) addEdge(v, TT, (int)(-d[v]), 0);
    }

    ll costAcc = 0;
    ll got = mcmf(SS, TT, nodeN, costAcc);
    if (got < need) printf("-1\n");
    else printf("%lld\n", costAcc);
    return 0;
}
