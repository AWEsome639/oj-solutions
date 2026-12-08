// LOJ #10069 "YBT 3.1 Exercise 4" Tree
// (original source: 2012 CNOI team mutual test / BZOJ 2654)
//
// Problem: undirected connected graph on V vertices with E edges.  Every edge
// is white (col = 0) or black (col = 1) and has weight w in [1, 100].  Find a
// spanning tree with EXACTLY `need` white edges whose total weight is
// minimum.  A solution is guaranteed to exist.
//
// Algorithm: WQS binary search (Lagrangian relaxation) over an offset delta
// added to every white edge, and Kruskal on the modified weights.
//
// Why it works
// ------------
// Let h(k) = minimum total weight of a spanning tree having exactly k white
// edges (+infinity if no such tree exists).  Spanning trees are the bases of
// a graphic matroid, so h is a discrete convex sequence: for any tree T1 with
// k-1 white edges and any tree T2 with k+1 white edges there is a tree T
// with k white edges and weight(T) <= (weight(T1)+weight(T2))/2 (basis
// exchange argument), hence
//     h(k) - h(k-1) <= h(k+1) - h(k)                                  (1)
// for every k where both sides are finite.
//
// For an integer delta define modified weights
//     w'(e) = w(e) + delta   if e is white,
//     w'(e) = w(e)           if e is black,
// and let
//     g(delta) = min_k [ h(k) + delta * (k - need) ].
// Running Kruskal on w' returns a spanning tree of minimum modified weight,
// so its modified weight is min_k [h(k) + delta*k], and
//     g(delta) = (that modified weight) - need*delta.
// Since g is a pointwise minimum of affine functions of delta it is concave.
// Because h(need) is finite and h is convex with INTEGER differences (the
// h(k) are integers), the Legendre transform has zero gap at the conjugate
// integer breakpoints:
//     g(delta) <= h(need) for every delta,  and  max_delta g(delta) = h(need).
//                                                                      (2)
// So the answer is g(delta*) for a maximizer delta*.
//
// The (discrete) slope of g at delta is (number of white edges in the chosen
// tree) - need, and that number is non-increasing in delta (parametric MST).
// We binary search the LARGEST integer delta for which the chosen tree still
// has at least `need` white edges.  At that transition g reaches its maximum,
// i.e. g(delta*) = h(need), and
//     h(need) = modified_sum - need*delta*
//             = orig_sum + (cnt - need) * delta*,
// where orig_sum and cnt are the original weight sum and the white edge
// count of the tree Kruskal chose at delta*.  If cnt > need we still get the
// correct value: (2) forces g(delta*) = h(need) exactly at the transition
// point, and the formula above IS g(delta*).
//
// Search range: exchanging one white edge for one black edge changes the
// original cost by at most 100 - 1 = 99, so every breakpoint lies in
// [-100, 100].  delta = -100 puts all white edges strictly before all black
// edges, hence produces the maximum possible number of white edges (>= need,
// because a tree with exactly need white edges exists); delta = 100 puts all
// white edges strictly after all black edges, hence produces the minimum
// possible number of white edges (<= need).  Thus the predicate
// "cnt >= need" is true exactly on a prefix of [-100, 100], and the binary
// search always terminates with at least one accepted delta.
//
// Ties: when two modified weights are equal we take the WHITE edge first.
// For a fixed delta this returns, among all minimum modified weight spanning
// trees, one with the MAXIMUM number of white edges (matroid greedy with a
// lexicographic tie-break); that is exactly the k minimizing h(k)+delta*k
// which the slope test needs.
//
// Complexity: O(log(201) * (E log E + E * alpha(V))) time, about 8 full
// Kruskal runs for V <= 5e4, E <= 1e5, 1 s / 512 MiB.  O(V + E) memory.

#include <cstdio>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w, col;   // col: 0 = white, 1 = black
};

static Edge e[100005];
static int ord[100005];
static int par[50005];
static int sz[50005];
static int V, E, need;
static int delta;

static int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

// Kruskal order for the current delta: smaller modified weight first,
// ties resolved in favour of white edges.
static bool before(int a, int b) {
    int wa = e[a].w + (e[a].col == 0 ? delta : 0);
    int wb = e[b].w + (e[b].col == 0 ? delta : 0);
    if (wa != wb) return wa < wb;
    return e[a].col < e[b].col;
}

int main() {
    if (scanf("%d %d %d", &V, &E, &need) != 3) return 0;
    for (int i = 0; i < E; ++i) {
        scanf("%d %d %d %d", &e[i].u, &e[i].v, &e[i].w, &e[i].col);
        ord[i] = i;
    }

    long long answer = 0;
    int lo = -100, hi = 100;
    while (lo <= hi) {
        delta = lo + (hi - lo) / 2;

        for (int i = 0; i < V; ++i) {
            par[i] = i;
            sz[i] = 1;
        }
        sort(ord, ord + E, before);

        long long origSum = 0;   // sum of ORIGINAL weights
        int cnt = 0;             // white edges used
        int used = 0;            // total edges used
        for (int k = 0; k < E && used < V - 1; ++k) {
            int id = ord[k];
            int ru = findRoot(e[id].u);
            int rv = findRoot(e[id].v);
            if (ru == rv) continue;
            if (sz[ru] < sz[rv]) {
                int t = ru;
                ru = rv;
                rv = t;
            }
            par[rv] = ru;
            sz[ru] += sz[rv];
            origSum += e[id].w;
            if (e[id].col == 0) ++cnt;
            ++used;
        }

        if (cnt >= need) {
            // g(delta) = modified_sum - need*delta
            //          = origSum + (cnt - need)*delta
            answer = origSum + (long long)(cnt - need) * delta;
            lo = delta + 1;
        } else {
            hi = delta - 1;
        }
    }

    printf("%lld\n", answer);
    return 0;
}
