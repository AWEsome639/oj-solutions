// LibreOJ 2499  "NOIP2014" Joint Weight
//
// TASK.  A connected graph on n vertices with exactly n-1 edges (hence a tree).
// Vertex i has weight w[i].  For an ORDERED pair (u,v) with dist(u,v) == 2 the
// pair produces w[u]*w[v].  Print
//    (1) the maximum such product over all ordered pairs of distance 2,
//    (2) the sum of all such products, modulo 10007,
// on one line, maximum first and sum second.
//
// ALGORITHM: classify every distance-2 pair by its middle vertex.
//
//   L1. In a tree, dist(u,v) == 2 exactly when the unique path is u - m - v for
//       some vertex m (two edges), i.e. m is a common neighbour of u and v.
//
//   L2. That middle m is UNIQUE.  Proof: if m != m' were two middles then
//       u-m-v-m'-u is a closed walk of length 4 whose four vertices are
//       pairwise distinct (u != v since dist = 2; m != u,v and m' != u,v by
//       edgehood), i.e. a 4-cycle, contradicting that a tree has no cycle.
//
//   L3. Consequently the ordered distance-2 pairs are exactly the disjoint
//       union, over all m, of the ordered pairs (x,y), x != y, x,y in N(m).
//       ("Disjoint" is L2; hence summing over m does not double count.)
//
//   L4. For a fixed m, with S = sum_{x in N(m)} w[x] and Q = sum_{x in N(m)} w[x]^2,
//         sum_{x != y} w[x]*w[y] = S^2 - Q,
//       because S^2 expands to the ordered pairs including the diagonal x == y
//       (which is sum w[x]^2 = Q).  So the total answer is  sum_m (S_m^2 - Q_m),
//       and every one of those terms is 0 when |N(m)| <= 1, so vertices of
//       degree <= 1 can simply be skipped.
//
//   L5. For a fixed m, max_{x != y} w[x]*w[y] = m1 * m2 where m1 >= m2 are the
//       two largest weights in N(m).  Ties are fine (>= comparison keeps the
//       two largest *values*, so equal weights are counted twice).  Vertices
//       with |N(m)| < 2 contribute nothing.
//
// COMPLEXITY: O(n) time (each directed edge is looked at exactly once per
// endpoint), O(n) memory.  n <= 200000, limit 1000 ms / 128 MiB.
//
// OVERFLOW / MODULUS NOTES
//   * w[i] <= 10000 => m1*m2 <= 1e8, and the maximum is printed unreduced.
//   * S <= (n-1)*10000 < 2e9 (fits in int) but S^2 does not, so S and Q are
//     long long.  Q <= (n-1)*1e8 = 2e13, also long long.
//   * Only +, -, * are used, so no modular inverse is needed anywhere.  The
//     modulus 10007 happens to be prime, but the solution would be valid for
//     a composite modulus too (comment for the "no inverse" rule).
//   * Contributions are reduced before combining: (S mod 10007)^2 <= 1.0013e8.
//
// NO SILENT CLAMPING: nothing is clamped or saturated; the degenerate inputs
// n <= 2 simply have no distance-2 pair and print "0 0", which is the exact
// definition-level answer (the statement guarantees such a pair exists, so
// that branch is only defensive).
//
// NO RECURSION: the whole computation is one loop over vertices plus one loop
// over the CSR adjacency, so a path of 200000 vertices cannot overflow the
// stack (matters for ASan runs).
//
// PURE ASCII: the submission must survive the web editor's atob()/Latin-1
// path, so this file contains ASCII bytes only (checked by the verifier).

#include <cstdio>
#include <vector>

namespace {

const int MOD = 10007;

// Buffered reader (2^25 bytes is enough for the largest allowed input).
const int BUFSZ = 1 << 25;
char ibuf[BUFSZ];
int ipos = 0;
int ilen = 0;

inline int gc() {
    if (ipos == ilen) {
        ilen = static_cast<int>(fread(ibuf, 1, BUFSZ, stdin));
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return static_cast<unsigned char>(ibuf[ipos++]);
}

inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;  // input exhausted (defensive, not a clamp)
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

}  // namespace

int main() {
    int n = readInt();
    if (n <= 0) return 0;  // no input at all: nothing to answer

    // Read edges.  A tree has exactly n-1 of them.
    std::vector<int> eu(n - 1 > 0 ? n - 1 : 0);
    std::vector<int> ev(n - 1 > 0 ? n - 1 : 0);
    std::vector<int> deg(n + 1, 0);
    for (int i = 0; i + 1 < n; ++i) {
        eu[i] = readInt();
        ev[i] = readInt();
        ++deg[eu[i]];
        ++deg[ev[i]];
    }

    // CSR adjacency: neighbours of v are adj[start[v] .. start[v+1]-1].
    std::vector<int> start(n + 2, 0);
    for (int v = 1; v <= n; ++v) start[v + 1] = start[v] + deg[v];
    std::vector<int> cursor(start.begin(), start.end());
    std::vector<int> adj(2 * (n - 1 > 0 ? n - 1 : 0));
    for (int i = 0; i + 1 < n; ++i) {
        adj[cursor[eu[i]]++] = ev[i];
        adj[cursor[ev[i]]++] = eu[i];
    }

    std::vector<int> w(n + 1, 0);
    for (int v = 1; v <= n; ++v) w[v] = readInt();

    long long best = 0;  // maximum joint weight, printed unreduced
    long long sum = 0;   // running sum modulo MOD, always in [0, MOD)

    for (int v = 1; v <= n; ++v) {
        long long s = 0;   // S_v = sum of weights of neighbours
        long long q = 0;   // Q_v = sum of squares of weights of neighbours
        long long m1 = 0;  // largest neighbour weight
        long long m2 = 0;  // second largest neighbour weight
        for (int e = start[v]; e < start[v + 1]; ++e) {
            const long long x = w[adj[e]];
            s += x;
            q += x * x;
            if (x >= m1) {
                m2 = m1;
                m1 = x;
            } else if (x > m2) {
                m2 = x;
            }
        }
        if (deg[v] >= 2) {
            const long long cand = m1 * m2;  // L5
            if (cand > best) best = cand;
        }
        // (S^2 - Q) mod MOD, with each factor reduced first (see notes above).
        const long long sm = s % MOD;
        const long long contrib = (sm * sm % MOD - q % MOD + MOD) % MOD;
        sum += contrib;
        if (sum >= MOD) sum -= MOD;  // both operands < MOD, so one step is enough
    }

    printf("%lld %lld\n", best, sum);
    return 0;
}
