// Hydro bzoj-P1497 (also luogu-P4174) -- [NOI2006] Maximum Profit.
//
// PROBLEM
//   N possible relay stations, station i costs P_i to build.
//   M customer groups; group j pays C_j iff both stations A_j and B_j exist.
//   Choose a set of stations maximizing (sum of C_j over served groups) -
//   (sum of P_i over built stations).  Print that maximum (>= 0, choose none).
//   Limits: N <= 5000, M <= 50000, 0 <= P_i,C_j <= 100.
//
// DERIVATION (maximum weight closure -> minimum cut)
//   1. Think of every customer group as an item of weight +C_j that may be
//      taken only if its two station items are taken; a station is an item of
//      weight -P_i.  "Take a set closed under the prerequisites" is exactly a
//      maximum weight closure of a directed graph: arc u->v means "taking u
//      forces taking v".
//   2. Build the standard flow network:
//        source S -> user j        capacity C_j
//        user j   -> station A_j   capacity INF
//        user j   -> station B_j   capacity INF
//        station i -> sink T       capacity P_i
//      A cut (X,Y), S in X, T in Y, is finite only if no user is in X with a
//      required station in Y (such a cut would pay INF).  Hence finite cuts
//      correspond bijectively to closed station sets: X = {S} + chosen users
//      + their stations.  The cut capacity then equals
//        sum_{user not in X} C_j + sum_{station in X} P_i
//      = totalProfit - (profit of chosen users - cost of chosen stations).
//      So min cut = totalProfit - max profit, and the answer is
//      totalProfit - maxflow(S,T).
//   3. INF must exceed every finite cut.  All finite cuts cost at most
//      totalProfit + totalCost, so INF = totalProfit + totalCost + 1 is safe
//      (each single INF arc is already more expensive than any finite cut).
//   4. Dinic.  BFS builds levels; the level graph here always has depth 3,
//      because the only forward arcs are S->user, user->station, station->T
//      and every residual back arc goes to a smaller level, so no path of
//      length > 3 survives.  The DFS is still written iteratively with an
//      explicit stack so that no recursion is used at all (large N rule).
//
// COMPLEXITY
//   V = N + M + 2 <= 55002, E = 3M + N arcs (6M + 2N with reverses).
//   Dinic: O(V^2 E) worst case, far below that on this 3-layer network;
//   memory O(V + E).  Flow value <= sum C_j <= 5e6, all sums fit in int,
//   long long is used for capacities anyway to rule out overflow.

#include <cstdio>
#include <cstring>
#include <climits>
#include <vector>

static const int MAXN = 5005;
static const int MAXM = 50005;
static const int MAXV = MAXN + MAXM + 2;
static const int MAXE = 2 * (3 * MAXM + MAXN) + 10;

static int n, m;
static int head[MAXV], nxt[MAXE], to[MAXE];
static long long cap[MAXE];
static int ecnt;
static int level[MAXV], it[MAXV];
static int que[MAXV], stk[MAXV], pe[MAXV];

static void addEdge(int u, int v, long long c) {
    to[ecnt] = v; cap[ecnt] = c; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; cap[ecnt] = 0; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

// Dinic with an explicit-stack blocking-flow DFS (no recursion).
static long long dinic(int s, int t) {
    long long flow = 0;
    for (;;) {
        memset(level, -1, sizeof(int) * (t + 1));
        int qh = 0, qt = 0;
        level[s] = 0;
        que[qt++] = s;
        while (qh < qt) {
            int u = que[qh++];
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (cap[e] > 0 && level[v] < 0) {
                    level[v] = level[u] + 1;
                    que[qt++] = v;
                }
            }
        }
        if (level[t] < 0) break;

        for (int i = 0; i <= t; ++i) it[i] = head[i];
        int top = 0;
        stk[0] = s;
        while (top >= 0) {
            int u = stk[top];
            if (u == t) {
                // Bottleneck along the current stack path.
                long long f = LLONG_MAX;
                for (int i = 1; i <= top; ++i) {
                    int e = pe[stk[i]];
                    if (cap[e] < f) f = cap[e];
                }
                for (int i = 1; i <= top; ++i) {
                    int e = pe[stk[i]];
                    cap[e] -= f;
                    cap[e ^ 1] += f;
                }
                flow += f;
                // Retreat to the tail of the FIRST saturated arc on the
                // path; every vertex above it is now unreachable along this
                // path (keeping an unsaturated arc above a saturated one
                // would re-augment the same path with bottleneck 0 forever).
                int k = top;
                for (int i = 1; i <= top; ++i) {
                    if (cap[pe[stk[i]]] == 0) { k = i - 1; break; }
                }
                top = k;
                continue;
            }
            int e = it[u];
            while (e != -1) {
                int v = to[e];
                if (cap[e] > 0 && level[v] == level[u] + 1) break;
                e = nxt[e];
            }
            it[u] = e;
            if (e == -1) {
                level[u] = -1;   // dead end: never enter u again this phase
                --top;
            } else {
                stk[top + 1] = to[e];
                pe[to[e]] = e;
                ++top;
            }
        }
    }
    return flow;
}

int main() {
    if (scanf("%d%d", &n, &m) != 2) return 0;

    static int p[MAXN];
    static int ua[MAXM], ub[MAXM], uc[MAXM];
    long long totalProfit = 0, totalCost = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &p[i]);
        totalCost += p[i];
    }
    for (int j = 0; j < m; ++j) {
        scanf("%d%d%d", &ua[j], &ub[j], &uc[j]);
        totalProfit += uc[j];
    }

    int s = n + m, t = n + m + 1;
    for (int i = 0; i <= t; ++i) head[i] = -1;
    ecnt = 0;

    const long long INF = totalProfit + totalCost + 1;
    for (int j = 0; j < m; ++j) {
        int user = n + j;
        addEdge(s, user, uc[j]);
        addEdge(user, ua[j] - 1, INF);
        addEdge(user, ub[j] - 1, INF);
    }
    for (int i = 0; i < n; ++i) addEdge(i, t, p[i]);

    long long flow = dinic(s, t);
    printf("%lld\n", totalProfit - flow);
    return 0;
}
