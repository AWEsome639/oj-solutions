// Hydro 5698 / luogu-P1640  [SCOI2010] consecutive attack game
//
// Statement: n pieces of equipment, piece i carries two attribute values a_i, b_i
// in [1, 10000]. A piece can be used at most once and contributes exactly one of
// its two values. The boss accepts values 1, 2, 3, ... strictly in this order,
// one piece per hit. Maximise the number of consecutive hits starting at 1.
//
// ---------------------------------------------------------------------------
// Derivation.
//
// 1) Matching model.  Build a multigraph G whose vertices are attribute values
//    and whose edges are pieces: piece (a,b) joins a and b (a == b gives a loop).
//    Choosing a piece for value v means "edge assigned to one of its end points",
//    each edge used at most once. So a run of k hits is exactly an injection
//    from {1..k} to pieces where the piece serving v is incident to v: a matching
//    saturating {1..k} in the bipartite incidence graph values-vs-pieces.
//
// 2) Components are independent: distinct components of G share no piece.
//    Fix one component C with v vertices and e edges (a loop counts as one edge
//    and as one incidence).
//
//    * e >= v  (C has a cycle): all v vertices can be saturated.
//      Proof: keep a spanning tree plus one extra edge; the result has v vertices
//      and v edges with exactly one cycle. Every cycle vertex takes the cycle edge
//      leaving it forward, every other vertex takes the edge to its parent. Those
//      taken edges are pairwise distinct and each vertex gets exactly one. A loop
//      is a cycle of length 1: its vertex takes the loop, branches take parent
//      edges. (The extra edge may also be a parallel edge: same argument.)
//
//    * e == v-1  (C is a tree; the single vertex with no edge, e = 0, included):
//      at most v-1 vertices are saturable, because the whole component owns only
//      e = v-1 pieces and Hall's condition on S = V(C) needs |N(S)| >= |S|.
//      Conversely *any* v-1 of them are saturable: root the tree at the one vertex
//      that stays unmatched, let every other vertex take the edge to its parent.
//      Dropping further vertices from that set keeps a valid matching, so any
//      subset of size <= v-1 is saturable.
//
// 3) Hence value k is unserviceable exactly when C(k) is a tree and k is the
//    largest vertex of C(k). Such a tree must leave one vertex unmatched, and
//    leaving the largest one unmatched keeps the whole prefix 1..k-1 intact.
//    Components are independent, therefore
//        answer = (min over tree components of max vertex) - 1,
//    and if every component of 1..VMAX meets a cycle the answer is VMAX itself
//    (a value above VMAX can never be hit).
//
// Implementation: one union-find over values 1..VMAX = 10000 carrying, per root,
// the component maximum and a "has cycle" flag (a union of two already connected
// vertices, in particular a loop, marks the cycle). Then scan k upward and stop at
// the first k that is the maximum of a tree component.
//
// Complexity: O(n * alpha(VMAX) + VMAX) time, O(VMAX) memory (n <= 10^6).
// All loops are iterative, path halving instead of recursion, values stay small.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <vector>
#include <utility>
#include <algorithm>

namespace {

const int MAXV = 10000;          // attribute values are guaranteed to lie in [1,10000]

int par[MAXV + 1];
int siz[MAXV + 1];
int mxv[MAXV + 1];
unsigned char cyc[MAXV + 1];

inline int findRoot(int x) {
    while (par[x] != x) {        // path halving, no recursion
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

// n edges (a_i, b_i) over the value universe 1..VMAX; returns the answer.
int solveCore(int n, const std::vector<std::pair<int,int> >& e, int VMAX) {
    for (int v = 1; v <= VMAX; ++v) {
        par[v] = v;
        siz[v] = 1;
        mxv[v] = v;
        cyc[v] = 0;
    }
    for (int i = 0; i < n; ++i) {
        int a = e[i].first, b = e[i].second;
        int ra = findRoot(a), rb = findRoot(b);
        if (ra == rb) {          // loop or a back edge: this component owns a cycle
            cyc[ra] = 1;
            continue;
        }
        if (siz[ra] < siz[rb]) std::swap(ra, rb);
        par[rb] = ra;
        siz[ra] += siz[rb];
        if (mxv[rb] > mxv[ra]) mxv[ra] = mxv[rb];
        if (cyc[rb]) cyc[ra] = 1;
    }
    for (int k = 1; k <= VMAX; ++k) {
        int r = findRoot(k);
        if (!cyc[r] && mxv[r] == k) return k - 1;   // value k is the first blocked one
    }
    return VMAX;                 // every value 1..VMAX is serviceable
}

// Buffered integer reader: 2*10^6 numbers have to fit into a 1 s limit.
struct Reader {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int len, pos;
    Reader() : len(0), pos(0) {}
    int getch() {
        if (pos >= len) {
            len = (int)std::fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return (unsigned char)buf[pos++];
    }
    bool readInt(int& out) {
        int c = getch();
        while (c != -1 && c <= ' ') c = getch();     // skip whitespace
        if (c == -1) return false;
        int sign = 1;
        if (c == '-') { sign = -1; c = getch(); }
        long long v = 0;
        while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = getch(); }
        out = (int)(sign * v);
        return true;
    }
};

} // namespace

int main() {
    Reader rd;
    int n;
    if (!rd.readInt(n)) return 0;
    std::vector<std::pair<int,int> > e;
    if (n > 0) e.reserve(n);
    for (int i = 0; i < n; ++i) {
        int a, b;
        if (!rd.readInt(a)) break;
        if (!rd.readInt(b)) break;
        e.push_back(std::make_pair(a, b));
    }
    std::printf("%d\n", solveCore((int)e.size(), e, MAXV));
    return 0;
}
