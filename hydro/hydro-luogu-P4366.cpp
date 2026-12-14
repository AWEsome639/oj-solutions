// luogu-P4366 [Code+#4] Shortest Path
//
// Model.
//   N cities 1..N.  Between ANY two cities i,j there is a directed edge of
//   weight (i xor j) * C, and additionally M given directed edges.  Asked
//   for the minimum distance A -> B.
//
// The graph is complete (N^2 edges), so it must be compressed.
//
// Key observation.
//   i xor j = sum of 2^k over the bit positions k where i and j differ.
//   Hence (i xor j) * C = sum over those k of (2^k * C).  So a direct edge
//   i -> j is equivalent to flipping the differing bits one at a time, a
//   flip of bit k costing 2^k * C.  We therefore run Dijkstra on the sparse
//   graph that, for every city i and every bit k, contains i -> i xor 2^k
//   of weight 2^k * C (only when the target stays in 0..N), together with
//   the M given edges.  Those bit edges are generated on the fly when a city
//   is popped, so they are never stored: memory stays O(N + M).
//
// Why city 0 is part of the graph.
//   A bit-flip route from i to j may have to pass through a value outside
//   1..N: clearing the differing bits of i first lands on i & j, which can
//   be 0.  Example: N = 8, i = 8, j = 7 needs 8 -> 0 -> 4 -> 6 -> 7; every
//   one-bit move out of 8 otherwise leaves 1..8.  Keeping 0 is harmless:
//   a route through 0 costs (i + j) * C >= (i xor j) * C, so the auxiliary
//   city can never beat a real direct edge.
//
// Correctness.
//   (>=) Every sparse-graph path is a walk in the real graph whose cost is a
//        sum of real edge weights, so the true distance is not larger.
//   (<=) A real edge (i,j) is replaced by the bit-flip chain: clear the
//        differing bits of i one by one, then set the differing bits of j
//        one by one.  Every intermediate value is either between i & j and
//        i, or a submask of j, hence inside 0..N, and the total cost is
//        exactly (i xor j) * C.
//   So the two shortest distances are equal, and the answer is exact.
//
// Complexity.
//   O((N log N + M) log N) time, O(N + M) memory.

#include <cstdio>
#include <vector>
#include <queue>

using namespace std;

typedef long long ll;
typedef pair<ll, int> pli;

static const ll INF = (ll)4e18;

int main() {
    int N, M, C;
    if (scanf("%d %d %d", &N, &M, &C) != 3) return 0;

    int bits = 0;                 // bit positions 0..bits-1 cover every xor
    while ((1 << bits) <= N) bits++;

    vector<vector<pair<int, int> > > shortcut(N + 1);
    for (int i = 0; i < M; i++) {
        int f, t, v;
        scanf("%d %d %d", &f, &t, &v);
        shortcut[f].push_back(make_pair(t, v));
    }
    int A, B;
    scanf("%d %d", &A, &B);

    vector<ll> dist(N + 1, INF);
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    dist[A] = 0;
    pq.push(make_pair(0LL, A));

    while (!pq.empty()) {
        pli top = pq.top(); pq.pop();
        ll d = top.first;
        int u = top.second;
        if (d != dist[u]) continue;          // stale entry

        // virtual edge: flip one bit, weight 2^k * C (generated on the fly)
        for (int k = 0; k < bits; k++) {
            int v = u ^ (1 << k);
            if (v <= N) {                    // 0 <= v is automatic
                ll nd = d + (ll)(1 << k) * C;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push(make_pair(nd, v));
                }
            }
        }
        // given one-way shortcuts
        for (size_t e = 0; e < shortcut[u].size(); e++) {
            int v = shortcut[u][e].first, w = shortcut[u][e].second;
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    printf("%lld\n", dist[B]);
    return 0;
}
