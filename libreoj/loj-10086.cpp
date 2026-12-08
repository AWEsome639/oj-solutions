// LibreOJ 10086 -- "Easy SSSP" (original: Vijos P1053)
//
// Task: directed weighted graph, n <= 1000, m <= 1e5, |w| <= 1e6, source S.
//   * negative cycle ANYWHERE in the graph  -> print exactly one line "-1";
//   * otherwise print d(S, i) for i = 1..n ("NoPath" if unreachable).
//
// Algorithm
// ---------
// 1) Global negative-cycle detection.
//    Add a virtual source q and a 0-weight edge q -> v for every vertex v.
//    G contains a negative cycle iff the augmented graph contains one that
//    is reachable from q -- and every vertex is reachable from q, so q
//    sees the whole graph.  Running Bellman-Ford from q decides it.
//    Initialising dis[v] = 0 for every v is exactly the state after the
//    first pass over the q -> v edges, so no explicit node is needed.
//    BF theorem: if no reachable negative cycle exists, all shortest
//    distances are realised by simple paths (<= n-1 edges), hence after
//    n-1 full relaxation rounds no edge can be relaxed any more.  So an
//    improvement during round n certifies a negative cycle; conversely a
//    negative cycle keeps producing improvements in every round, so the
//    test never misses one.
//
// 2) Shortest distances from S.
//    At this point the graph has no negative cycle at all, so SPFA
//    (queue-based Bellman-Ford) terminates and computes exact distances.
//    Any vertex whose distance is still INF is not reachable from S and
//    must be printed as "NoPath" (case sensitive, as in the statement).
//
// 3) d(S,S) = 0 follows from the algorithm; it is printed as 0.
//
// Complexity: O(n*m) worst case for the detection pass and O(n*m) worst
// case for SPFA; memory O(n+m).  For n=1000, m=1e5 both are comfortable.
//
// Compile: g++ -std=c++14 -O2 -Wall -Wextra -o loj10086 loj-10086.cpp

#include <cstdio>
#include <cstring>
#include <deque>

namespace {

const int MAXN = 1005;
const int MAXM = 100005;
const long long INF = 4000000000000000000LL;

int n, m, s;
int eu[MAXM], ev[MAXM], ew[MAXM];   // edge list for Bellman-Ford
int head[MAXN], nxt[MAXM], to[MAXM], wt[MAXM], ecnt;
long long dis[MAXN];
bool inq[MAXN];

inline void addEdge(int a, int b, int c) {
    to[ecnt] = b;
    wt[ecnt] = c;
    nxt[ecnt] = head[a];
    head[a] = ecnt++;
}

}  // namespace

int main() {
    if (scanf("%d %d %d", &n, &m, &s) != 3) return 0;

    memset(head, -1, sizeof(head));
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        if (scanf("%d %d %d", &a, &b, &c) != 3) return 0;
        eu[i] = a;
        ev[i] = b;
        ew[i] = c;
        addEdge(a, b, c);
    }

    // ---- 1) negative cycle anywhere: Bellman-Ford from a virtual root ----
    for (int v = 1; v <= n; ++v) dis[v] = 0;  // 0-weight edges from the root
    bool negativeCycle = false;
    for (int round = 1; round <= n; ++round) {
        bool changed = false;
        for (int i = 0; i < m; ++i) {
            long long cand = dis[eu[i]] + (long long)ew[i];
            if (cand < dis[ev[i]]) {
                dis[ev[i]] = cand;
                changed = true;
            }
        }
        if (!changed) break;             // distances are final
        if (round == n) negativeCycle = true;  // still improving: negative cycle
    }
    if (negativeCycle) {
        printf("-1\n");
        return 0;
    }

    // ---- 2) shortest distances from S: SPFA ----
    for (int v = 1; v <= n; ++v) {
        dis[v] = INF;
        inq[v] = false;
    }
    std::deque<int> q;
    dis[s] = 0;
    q.push_back(s);
    inq[s] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        inq[u] = false;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            long long cand = dis[u] + (long long)wt[e];
            if (cand < dis[v]) {
                dis[v] = cand;
                if (!inq[v]) {
                    inq[v] = true;
                    // small-label-first keeps the queue short in practice
                    if (!q.empty() && dis[v] < dis[q.front()])
                        q.push_front(v);
                    else
                        q.push_back(v);
                }
            }
        }
    }

    // ---- 3) output ----
    for (int v = 1; v <= n; ++v) {
        if (dis[v] == INF)
            printf("NoPath\n");
        else
            printf("%lld\n", dis[v]);
    }
    return 0;
}
