// LOJ 2732 "JOISC 2016 Day 2" Employment Plan.
// displayId = API id = 2732 (getProblem meta.id == meta.displayId == 2732).
//
// ---------------------------------------------------------------------------
// Statement (short form)
//   N candidates, candidate i has an integer evaluation value A_i (it can be
//   changed by updates).  There are M operations:
//     type 1 B : every candidate with evaluation value >= B is hired.  Hired
//                candidates are split into groups: a and b (a < b) are in the
//                same group iff every c with a <= c <= b is hired as well.
//                Print the number of groups.
//     type 2 C D: set A_C = D (point assignment).
//   Constraints: 1 <= N, M <= 2e5; 1 <= A_i, B, D <= 1e9; 1 <= C <= N.
//   Time 5000 ms, memory 512 MiB, checker = lines (case sensitive),
//   standard IO (judgeInfo has no fileIo field, so no freopen).
//
// ---------------------------------------------------------------------------
// Model
//
//   For a threshold B let H(B) = { i : A_i >= B }.  The hired candidates are
//   the vertices of the path 1 - 2 - ... - N, and the problem asks for the
//   number of connected components (maximal contiguous runs) of the induced
//   subgraph on H(B).  For any vertex subset H of a path,
//
//        #runs(H) = |H| - #(edges of the path with both endpoints in H).
//
//   Proof.  Every maximal run of length L contributes L vertices and L-1
//   internal edges of the path; summing over the runs gives |H| and the total
//   number of internal edges.  Hence runs = |H| - internal_edges.
//
//   Therefore with
//        C1(B) = #{ i          : A_i >= B },
//        C2(B) = #{ i = 1..N-1 : min(A_i, A_{i+1}) >= B },
//   the answer of a type-1 query is C1(B) - C2(B).  This identity also covers
//   the degenerate cases: if nobody is hired, C1 = C2 = 0 and the answer is 0.
//
// Data structure
//   Compress every value that can ever appear: the initial A_i, every query
//   parameter B, and every update parameter D (all queries are read first, so
//   the compression set is known; this is the "offline" part of the solution).
//   Keep two Fenwick trees over the compressed values:
//        F1[v] = number of indices i with A_i = v,
//        F2[v] = number of indices i in [1, N-1] with min(A_i, A_{i+1}) = v.
//   If r(B) is the number of compressed values strictly smaller than B, then
//        C1(B) = N       - F1.prefix(r(B)),
//        C2(B) = (N - 1) - F2.prefix(r(B)),
//   because prefix(r(B)) counts the entries whose value is < B.
//
//   A point assignment A_C = D changes only A_C, the pair (C-1, C) and the
//   pair (C, C+1); remove the old value/minimum and insert the new one in the
//   corresponding Fenwick tree.  Nothing else in the two multisets changes.
//
// Correctness proof
//   (1) The run count formula is proved above for an arbitrary subset H of
//       the vertices of a path, so it is valid for H(B) for every B.
//   (2) C1 and C2 are maintained exactly: the initial construction inserts
//       every A_i and every adjacent minimum once.  A point assignment only
//       alters these four quantities (A_C and the one or two adjacent
//       minima), and the code removes exactly the old values and inserts
//       exactly the new ones, therefore after every operation F1 and F2
//       still describe the current array.
//   (3) A type-1 query evaluates C1(B) - C2(B) by counting, in both trees,
//       how many stored values are < B and subtracting from the totals N and
//       N-1.  By (2) this is exactly #runs(H(B)).
//   Hence every printed number is the required group count.
//
// Complexity
//   Let V <= N + 2M be the number of distinct compressed values.
//   O(N log V) to build, O(log V) per operation, O(N + M) memory.
//   With N, M <= 2e5 and V <= 6e5 this is tiny compared with 5000 ms.
//
// The algorithm uses no division and no modular inverse: answers are exact
// counts below 2e5 stored in plain int (division appears only in printing).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <algorithm>
#include <vector>

namespace {

const int MAXN = 200005;

int n, m;
int a[MAXN];
int qtype[MAXN];
int qx[MAXN];
int qy[MAXN];

struct Fenwick {
    int n;
    int *tree;

    void init(int n_, int *storage) {
        n = n_;
        tree = storage;
        for (int i = 0; i <= n; ++i) tree[i] = 0;
    }
    void add(int pos, int delta) {
        for (int i = pos; i <= n; i += i & (-i)) tree[i] += delta;
    }
    // Sum of positions 1..pos.  Both trees are indexed by the GLOBAL
    // compressed value rank, so every real call has pos <= V-1 < V = n and
    // the clamp never fires; it is a defensive guard only.  It protects the
    // tree from a caller that passes n+1, it never clamps an input value.
    int prefix(int pos) const {
        if (pos > n) pos = n;
        int s = 0;
        for (int i = pos; i > 0; i -= i & (-i)) s += tree[i];
        return s;
    }
};

int tree1[MAXN * 3 + 5];
int tree2[MAXN * 3 + 5];

int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int sign = 1;
    if (c == '-') { sign = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * sign;
}

}  // namespace

int main() {
    n = readInt();
    m = readInt();
    for (int i = 1; i <= n; ++i) a[i] = readInt();

    std::vector<int> vals;
    vals.reserve(n + 2 * m);
    for (int i = 1; i <= n; ++i) vals.push_back(a[i]);
    for (int j = 0; j < m; ++j) {
        qtype[j] = readInt();
        if (qtype[j] == 1) {
            qx[j] = readInt();
            qy[j] = 0;
            vals.push_back(qx[j]);
        } else {
            qx[j] = readInt();
            qy[j] = readInt();
            vals.push_back(qy[j]);
        }
    }
    std::sort(vals.begin(), vals.end());
    vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    const int V = (int)vals.size();

    // rank(v) = 1 + number of compressed values strictly smaller than v.
    // Every value we ever insert is in vals, so lower_bound always hits.
    auto rank_of = [&vals](int v) -> int {
        return (int)(std::lower_bound(vals.begin(), vals.end(), v) - vals.begin()) + 1;
    };

    Fenwick f1, f2;
    f1.init(V, tree1);
    // Both trees are indexed by GLOBAL compressed ranks, so both need V
    // positions; F2 simply never contains a rank of a pair that does not
    // exist (n = 1).  Do not size F2 by n - 1: ranks can exceed n - 1.
    f2.init(V, tree2);

    for (int i = 1; i <= n; ++i) f1.add(rank_of(a[i]), 1);
    for (int i = 1; i < n; ++i) f2.add(rank_of(std::min(a[i], a[i + 1])), 1);

    std::vector<int> out;
    out.reserve(m);

    for (int j = 0; j < m; ++j) {
        if (qtype[j] == 1) {
            const int B = qx[j];
            const int r = (int)(std::lower_bound(vals.begin(), vals.end(), B) - vals.begin());
            const int c1 = n - (r > 0 ? f1.prefix(r) : 0);
            int c2 = 0;
            if (n >= 2) c2 = (n - 1) - (r > 0 ? f2.prefix(r) : 0);
            out.push_back(c1 - c2);
        } else {
            const int c = qx[j];
            const int d = qy[j];
            const int old = a[c];
            if (old != d) {
                f1.add(rank_of(old), -1);
                f1.add(rank_of(d), 1);
                if (c > 1) {
                    const int other = a[c - 1];
                    const int om = std::min(other, old);
                    const int nm = std::min(other, d);
                    if (om != nm) {
                        f2.add(rank_of(om), -1);
                        f2.add(rank_of(nm), 1);
                    }
                }
                if (c < n) {
                    const int other = a[c + 1];
                    const int om = std::min(old, other);
                    const int nm = std::min(d, other);
                    if (om != nm) {
                        f2.add(rank_of(om), -1);
                        f2.add(rank_of(nm), 1);
                    }
                }
                a[c] = d;
            }
        }
    }

    // Buffered output; one answer per type-1 query, in input order.
    {
        const int OUTBUF = 1 << 16;
        char buf[OUTBUF];
        int len = 0;
        for (size_t k = 0; k < out.size(); ++k) {
            int x = out[k];
            char tmp[16];
            int t = 0;
            if (x == 0) tmp[t++] = '0';
            while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
            while (t > 0) {
                if (len == OUTBUF) { fwrite(buf, 1, len, stdout); len = 0; }
                buf[len++] = tmp[--t];
            }
            if (len == OUTBUF) { fwrite(buf, 1, len, stdout); len = 0; }
            buf[len++] = '\n';
        }
        if (len > 0) fwrite(buf, 1, len, stdout);
    }
    return 0;
}
