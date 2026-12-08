// LibreOJ 10064 / "Dark Castle" (YBT 3.1 example 1)
// Given an undirected weighted graph on N vertices, count the spanning trees T
// such that for every i, dist_T(1,i) == dist_G(1,i). Output the count mod 2^31-1.
//
// ALGORITHM
//   1) Dijkstra from 1 -> d[v].
//   2) For each v != 1, c[v] = number of original edges (u,v) with
//      d[u] + w(u,v) == d[v].
//   3) answer = product of c[v] over v = 2..N, modulo 2^31-1.
//   4) If some vertex is unreachable (d[v] = INF), answer is 0.
//
// PROOF (bijection between valid trees and parent choices)
//   (=>) Let T be valid. Root it at 1 and let p(v) be the parent of v != 1.
//        In T, S[v] = S[p(v)] + w(p(v),v). Since S[x] = D[x] for every x,
//        D[v] = D[p(v)] + w(p(v),v), so the tree edge (p(v),v) is counted
//        by c[v]. Hence every valid tree maps to a vector of counted edges.
//   (<=) Conversely, for every v != 1 pick any edge (p(v),v) with
//        D[p(v)] + w = D[v]. Because w >= 1, D[p(v)] < D[v]; following
//        parents strictly decreases D, and every v != 1 has a parent, so the
//        walk can only terminate at vertex 1. Thus the N-1 chosen edges are
//        connected and acyclic: a spanning tree. Along any root path,
//        S[v] = S[p(v)] + w = D[p(v)] + w = D[v] by induction, so the tree
//        is valid.
//   A rooted spanning tree is uniquely determined by its parent vector, so
//   distinct choices give distinct trees, and the map above is a bijection.
//   The choices for different v are independent, hence the product.
//
// OVERFLOW: c[v] <= N-1 <= 999 and MOD = 2^31-1, so a product is at most
//   (2^31-2)*999 < 2^42, safe in long long. Distances are at most 999*200.
//   No shift with a variable count is used (only the constant 1 << 16).
//   No math library functions are used.
//
// EDGE CASES: disconnected graph -> 0 (a tree cannot span it); N = 1 -> 1.
// There is no clamping anywhere: every reported value is the exact answer.

#include <cstdio>
#include <queue>
#include <utility>
#include <vector>
#include <functional>

typedef long long ll;

static const ll MOD = 2147483647LL;  // 2^31 - 1
static const int MAXN = 1005;
static const int MAXE = 1000005;     // 2 * 499500

static int head[MAXN], nxt[MAXE], to[MAXE], wt[MAXE];
static int ecnt = 0;

static inline void addEdge(int u, int v, int w) {
    to[ecnt] = v;
    wt[ecnt] = w;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

// Buffered integer reader: 1.5M integers must fit in a 1 s limit.
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static ll dist_[MAXN];
static char done_[MAXN];

int main() {
    int n = readInt();
    int m = readInt();

    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < m; ++i) {
        int x = readInt();
        int y = readInt();
        int l = readInt();
        addEdge(x, y, l);
        addEdge(y, x, l);
    }

    const ll INF = (ll)1e18;
    for (int i = 1; i <= n; ++i) {
        dist_[i] = INF;
        done_[i] = 0;
    }

    typedef std::pair<ll, int> Node;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node> > pq;
    dist_[1] = 0;
    pq.push(Node(0, 1));
    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();
        int u = cur.second;
        if (done_[u]) continue;
        if (cur.first != dist_[u]) continue;
        done_[u] = 1;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            ll nd = dist_[u] + wt[e];
            if (nd < dist_[v]) {
                dist_[v] = nd;
                pq.push(Node(nd, v));
            }
        }
    }

    ll ans = 1;
    for (int v = 2; v <= n && ans != 0; ++v) {
        if (dist_[v] >= INF) {  // unreachable: no spanning tree can match D
            ans = 0;
            break;
        }
        ll c = 0;
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (dist_[u] + wt[e] == dist_[v]) ++c;
        }
        // c is never 0 for a reachable v (its shortest path has a last edge);
        // a 0 here would mean the graph is inconsistent, so keeping the factor
        // is exact rather than a clamp.
        ans = ans * (c % MOD) % MOD;
    }

    printf("%lld\n", ans);
    return 0;
}
