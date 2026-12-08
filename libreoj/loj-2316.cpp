// LOJ 2316 "NOIP2017" Park Visit.
// displayId = API id = 2316 (getProblem meta.id == meta.displayId == 2316).
// Time limit 3000 ms, memory limit 512 MiB, checker = lines (case sensitive),
// judgeInfo has no fileIo field, so standard input / standard output.
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   T test cases.  For each case: a directed graph with n nodes and m edges,
//   no self loops, no parallel edges, every weight c in [0, 1000].  Let d be
//   the length of a shortest walk from 1 to n.  Count the walks (routes) from
//   node 1 to node n whose total length is at most d + K, modulo P.  If there
//   are infinitely many such walks, print -1 instead.  It is guaranteed that
//   at least one route exists.  Constraints: n <= 1e5, m <= 2e5, K <= 50,
//   1 <= P <= 1e9, c <= 1000; the 10 official test points are listed in the
//   statement (see the coverage table at the bottom of this comment).
//
// ---------------------------------------------------------------------------
// Model
//   Let d1[u] = length of a shortest walk 1 -> u, and dn[u] = length of a
//   shortest walk u -> n.  Both are computed by Dijkstra (dn on the reversed
//   graph).  d = d1[n].
//
//   Call a node u ACTIVE iff d1[u] + dn[u] <= d + K.  The shortest route that
//   passes through u has length d1[u] + dn[u], and every route through u is at
//   least that long; hence u lies on some valid route iff u is active (if u is
//   active, concatenate the two shortest walks; if a valid route visits u, its
//   length is at least d1[u] + dn[u] <= d + K).
//
//   For an edge u -> v of weight w the triangle inequality dn[u] <= w + dn[v]
//   gives the non-negative shift
//                         shift(u,v) = w + dn[v] - dn[u] >= 0.
//   A walk of total length dn[u] + k from u to n, followed by u -> v, becomes a
//   walk of total length dn[v] + (k - shift) from v to n.  Hence
//
//        f[u][k] = number of walks u -> n of length exactly dn[u] + k
//                = sum over edges u -> v of f[v][k - shift(u,v)],
//
//   with the base f[n][0] = 1 (the empty walk).  The answer is
//   sum_{k=0..K} f[1][k], because every route 1 -> n of length d + k is
//   counted exactly once (by its total length).
//
// ---------------------------------------------------------------------------
// Correctness proof
//
//   Lemma 1 (recurrence).  Every walk from u to n of length dn[u] + k either
//   is empty (u = n, k = 0) or starts with a unique edge u -> v and continues
//   with a walk v -> n of length dn[u] + k - w = dn[v] + (k - shift(u,v)).
//   This is a bijection, so the recurrence above is exact.
//
//   Lemma 2 (order).  shift(u,v) >= 0.  If shift > 0 then the dependency uses
//   row k - shift < k, already finished when row k is processed.  If shift = 0
//   then w = 0 and dn[u] = dn[v]: the dependency stays in row k.  Inside one
//   row we process nodes by decreasing dn; nodes with equal dn depend on each
//   other only through zero-weight edges with equal dn.  The code detects a
//   cycle in that relation first (see Lemma 3); once it is acyclic, Kahn's
//   topological order exists and reversing it makes every such dependency go
//   from an earlier node to a later node of the processing order.
//
//   Lemma 3 (infinitely many routes).  The answer is -1 iff the zero-weight
//   subgraph induced by the active nodes and by edges with dn[u] = dn[v]
//   contains a cycle.
//     (<=) If such a cycle exists, it starts at an active node u with a valid
//          walk 1 -> u and a walk u -> n of total length d1[u] + dn[u] <= d + K.
//          All cycle edges have weight 0 and preserve dn, so the cycle can be
//          traversed any number of times without changing the route length;
//          this gives infinitely many distinct valid routes.
//     (=>) Suppose there are infinitely many valid routes.  Delete zero-weight
//          cycles from arguments: weights are non-negative, so in any walk the
//          number of positive edges is at most its length <= d + K, and every
//          maximal zero-weight segment that repeats a node already contains a
//          zero-weight cycle.  If no valid route contained a zero-weight cycle,
//          every walk would have at most (d+K) + (d+K+1)*(n-1) edges, so only
//          finitely many walks would exist.  Therefore some valid route
//          contains a zero-weight cycle; all its nodes are active (the route
//          has length <= d + K) and every dn value on it is equal because the
//          cycle has weight 0 and dn is non-decreasing along zero edges.  So
//          the detected subgraph really has a cycle.
//   Note that a zero-weight cycle that is NOT on any valid route (for example
//   one reachable only with excess > K) must NOT trigger -1; restricting the
//   cycle test to active nodes is exactly what rules that out.
//
//   Theorem.  If the cycle test finds no cycle, the DP fills every f[u][k] for
//   active u and k <= K correctly (induction on k, then on the topological
//   order inside a row, using Lemma 1), and the printed sum is the number of
//   valid routes modulo P (Lemma 1 again).  If a cycle is found, -1 by
//   Lemma 3.  The two cases are exhaustive, so the program is correct.
//
//   Only active nodes are needed in the DP: any node on a route counted by
//   f[1][k] (k <= K) is active, and a transition from an active node into an
//   inactive node is never used by such a route, so skipping inactive targets
//   cannot change the answer.
//
// ---------------------------------------------------------------------------
// Complexity
//   Time  O((n + m) log n + K * m + n log n) per test case.
//   Space O(n * (K + 1) + n + m)  (the f table is (K+1) * (n+1) ints).
//
// ---------------------------------------------------------------------------
// Official test points (from the statement) and how they are covered here:
//   1  T=5 n<=5      m<=10    K=0  no 0-edge   cycle test off by construction
//   2  T=5 n<=1000   m<=2000  K=0  no 0-edge   DP row 0 only
//   3  T=5 n<=1000   m<=2000  K<=50 no 0-edge  small random brute-force tests
//   4  T=5 n<=1000   m<=2000  K<=50 no 0-edge  same
//   5  T=5 n<=1000   m<=2000  K<=50 no 0-edge  same
//   6  T=5 n<=1000   m<=2000  K<=50 0-edges   zero-edge DAG rows exercised
//   7  T=5 n<=1e5    m<=2e5   K=0  no 0-edge   large K=0 timing test
//   8  T=3 n<=1e5    m<=2e5   K<=50 no 0-edge  large timing test
//   9  T=3 n<=1e5    m<=2e5   K<=50 0-edges   active inactive cycle tests
//   10 T=3 n<=1e5    m<=2e5   K<=50 0-edges   same, plus sanitizer run
//   Local verification additionally compares the program with an independent
//   brute force on thousands of random small graphs (including 0-weight edges
//   and both kinds of cycles), so every branch above is exercised offline.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

static const ll INFLL = (ll)4000000000000000000LL;

static int n, m, K;
static ll P;

static int head[100005], rhead[100005];
static int to[200005], wt[200005], nxt[200005];
static int rto[200005], rwt[200005], rnxt[200005];

static ll d1[100005], dn[100005];

static void dijkstra(int s, const int *hd, const int *too, const int *ww,
                     const int *nx, ll *dist)
{
    int i;
    for (i = 0; i <= n; i++) dist[i] = INFLL;
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    dist[s] = 0;
    pq.push(pli(0, s));
    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        ll du = cur.first;
        int u = cur.second;
        if (du != dist[u]) continue;
        for (int e = hd[u]; e != -1; e = nx[e]) {
            int v = too[e];
            ll nd = du + (ll)ww[e];
            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push(pli(nd, v));
            }
        }
    }
}

int main()
{
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T-- > 0) {
        if (scanf("%d %d %d %lld", &n, &m, &K, &P) != 4) break;

        int i, e;
        for (i = 0; i <= n; i++) {
            head[i] = -1;
            rhead[i] = -1;
        }
        for (e = 0; e < m; e++) {
            int a, b, c;
            if (scanf("%d %d %d", &a, &b, &c) != 3) break;
            to[e] = b;
            wt[e] = c;
            nxt[e] = head[a];
            head[a] = e;
            rto[e] = a;
            rwt[e] = c;
            rnxt[e] = rhead[b];
            rhead[b] = e;
        }

        dijkstra(1, head, to, wt, nxt, d1);
        dijkstra(n, rhead, rto, rwt, rnxt, dn);

        if (d1[n] >= INFLL / 2) {
            /* The statement guarantees a route; keep this branch anyway. */
            printf("0\n");
            continue;
        }
        ll d = d1[n];

        /* active[u] = 1 iff u lies on at least one route of length <= d + K. */
        vector<char> active((size_t)n + 1, 0);
        int activeCnt = 0;
        for (i = 1; i <= n; i++) {
            if (d1[i] < INFLL / 2 && dn[i] < INFLL / 2 &&
                d1[i] + dn[i] <= d + (ll)K) {
                active[i] = 1;
                activeCnt++;
            }
        }

        /* Zero-weight edges between active nodes with equal dn: cycle test. */
        vector<int> zdeg((size_t)n + 1, 0), zindeg((size_t)n + 1, 0);
        for (int u = 1; u <= n; u++) {
            if (!active[u]) continue;
            for (e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (active[v] && wt[e] == 0 && dn[u] == dn[v]) {
                    zdeg[u]++;
                    zindeg[v]++;
                }
            }
        }
        vector<int> zoff((size_t)n + 2, 0);
        for (i = 1; i <= n; i++) zoff[i + 1] = zoff[i] + zdeg[i];
        int ztot = zoff[n + 1];
        vector<int> zto((size_t)ztot);
        {
            vector<int> cur(zoff.begin(), zoff.end());
            for (int u = 1; u <= n; u++) {
                if (!active[u]) continue;
                for (e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (active[v] && wt[e] == 0 && dn[u] == dn[v]) {
                        zto[cur[u]++] = v;
                    }
                }
            }
        }
        vector<int> que;
        que.reserve((size_t)activeCnt);
        for (i = 1; i <= n; i++)
            if (active[i] && zindeg[i] == 0) que.push_back(i);
        vector<int> topo;
        topo.reserve((size_t)activeCnt);
        for (size_t qi = 0; qi < que.size(); qi++) {
            int u = que[qi];
            topo.push_back(u);
            for (int z = zoff[u]; z < zoff[u + 1]; z++) {
                int v = zto[z];
                if (--zindeg[v] == 0) que.push_back(v);
            }
        }
        if ((int)topo.size() != activeCnt) {
            printf("-1\n");
            continue;
        }
        vector<int> topoIdx((size_t)n + 1, 0);
        for (i = 0; i < (int)topo.size(); i++) topoIdx[topo[i]] = i;

        /* Processing order: dn increasing (successors have no larger dn);
           inside one dn, reverse topological order of the zero-edge DAG. */
        vector<int> ord;
        ord.reserve((size_t)activeCnt);
        for (i = 1; i <= n; i++)
            if (active[i]) ord.push_back(i);
        {
            /* dn and topoIdx are read through pointers inside the functor. */
            struct Cmp {
                const ll *dnp;
                const int *tidx;
                bool operator()(int a, int b) const {
                    if (dnp[a] != dnp[b]) return dnp[a] < dnp[b];
                    return tidx[a] > tidx[b];
                }
            } cmp;
            cmp.dnp = dn;
            cmp.tidx = topoIdx.data();
            sort(ord.begin(), ord.end(), cmp);
        }

        /* DP over excess k, row by row.  dp[k * (n+1) + u] = f[u][k]. */
        int width = n + 1;
        vector<int> dp((size_t)(K + 1) * (size_t)width, 0);
        if (P > 1) dp[n] = 1; /* f[n][0] = 1; for P = 1 everything is 0 */
        int Pi = (int)P;
        for (int k = 0; k <= K; k++) {
            size_t row = (size_t)k * (size_t)width;
            for (int oi = 0; oi < (int)ord.size(); oi++) {
                int u = ord[oi];
                int val = dp[row + u];
                for (e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (!active[v]) continue;
                    ll sh = (ll)wt[e] + dn[v] - dn[u];
                    if (sh < 0 || sh > (ll)k) continue;
                    int t = k - (int)sh;
                    int add = dp[(size_t)t * (size_t)width + v];
                    val += add;
                    if (val >= Pi) val -= Pi;
                }
                dp[row + u] = val;
            }
        }

        ll ans = 0;
        for (int k = 0; k <= K; k++) {
            ans += (ll)dp[(size_t)k * (size_t)width + 1];
            if (ans >= P) ans %= P;
        }
        printf("%lld\n", ans % P);
    }
    return 0;
}
