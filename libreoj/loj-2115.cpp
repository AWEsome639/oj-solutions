// LibreOJ #2115 "HNOI2015" -- Luo Yi Feng Yin (maple sound) / arborescence count
// ---------------------------------------------------------------------------
// Statement (short). A DAG G on n vertices, vertex 1 has in-degree 0, every
// vertex is reachable from 1, and G contains at least one spanning arborescence
// rooted at 1. One extra edge x -> y (different from every existing edge, a
// self loop is allowed) is added. Output the number of spanning arborescences
// of the new graph rooted at vertex 1, modulo 1e9+7.
// Constraints n <= 1e5, n-1 <= m <= min(2e5, n(n-1)/2), 1000 ms, 256 MiB,
// checker = lines.
//
// ---------------------------------------------------------------------------
// Idea.
//
// Lemma 1 (in-edge picking).  In any digraph, an arborescence rooted at 1 with
//   vertex set [n] is exactly the same object as a choice of one incoming arc
//   for every vertex v != 1 such that the chosen arc set has no directed cycle.
//   Proof. n-1 arcs, in-degree of every v != 1 equal to 1, in-degree of 1 equal
//   to 0.  Following in-arcs backwards from any vertex never repeats (no cycle)
//   and therefore stops at the only vertex without an in-arc, namely 1; reading
//   that walk backwards gives a path 1 -> v.  So the chosen arcs form a spanning
//   tree rooted at 1.  The converse is immediate.  QED.
//
// Lemma 2 (DAG: no bad choices).  If G is acyclic, every choice in Lemma 1 is
//   cycle-free, so the answer for G alone is prod_{v != 1} deg(v), where
//   deg(v) = in-degree of v in G.  (The premise guarantees deg(v) >= 1 for
//   every v != 1, so this product is a positive integer.)
//
// Lemma 3 (all bad choices look the same).  Let G' = G + (x -> y) and
//   deg'(v) = deg(v) + [v == y].  A choice (Lemma 1) is bad iff it contains a
//   directed cycle; by Lemma 2 such a cycle must use the new arc x -> y.  Hence
//   it has the shape x -> y -> v1 -> ... -> vk = x, where every arc y -> v1,
//   vi -> vi+1 is an arc of G, i.e. a path y ~~> x in G.  In a bad choice the
//   in-arcs of y, v1, ..., vk are forced (y takes the new arc, each vi takes the
//   previous arc of the path) and every other vertex v != 1 picks freely among
//   its deg'(v) in-arcs.  So
//
//       #bad = sum over paths P: y ~~> x in G of  prod_{v not in P, v != 1} deg'(v).
//
//   Distinct paths give distinct forced arc sets, and a bad choice determines
//   its unique cycle, so no choice is counted twice.  A cycle can never contain
//   vertex 1 (1 has no in-arc in a choice), therefore a cycle exists only when
//   y != 1.  In particular if y == 1 the new arc is an in-arc of 1 and is never
//   picked: the answer is unchanged, prod_{v != 1} deg'(v) = prod_{v != 1} deg(v).
//
// Answer computation.  Let T = prod_{v != 1} deg'(v) (the total number of
// choices) and let
//       S(v) = sum over paths y ~~> v of prod_{u in path} 1/deg'(u).
// Then #bad = T * S(x), because every factor deg'(v) of T is either cancelled by
// the inverse in the path product or kept.  S obeys
//       S(y) = 1/deg'(y),   S(v) = (1/deg'(v)) * sum_{u -> v} S(u)   for v != y,
//       S(1) = 0  (deg'(1) = 0 when y != 1; no path in G can end at 1 anyway),
// which is one topological sweep.  Answer = T - T * S(x) (mod 1e9+7).
// All divisions are by integers in [1, m+1] and 1e9+7 is prime and larger than
// m+1, so every inverse exists (no inverse is ever taken of 0: if some
// deg'(v) = 0 the product T is 0 and the answer is 0, handled separately).
//
// Complexity: O(n + m) time, O(n + m) memory.
//
// Overflow / UB notes: every modular product is < 1e9+7 squared = 1e18+ < 2^63,
// so plain long long is enough.  All indices used on the inverse table lie in
// [1, m+1].  There are no shifts, no floating point, no recursion.
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstring>

namespace {

const int MAXN = 100005;
const int MAXM = 200005;
const long long MOD = 1000000007LL;

int n, m, xs, ys;

int head[MAXN];          // out-arc adjacency of G (forward stars)
int enxt[MAXM + 5];
int eto[MAXM + 5];
int ecnt;

int indegG[MAXN];        // deg(v) in G
int degP[MAXN];          // deg'(v) = deg(v) + [v == y], only when y != 1
int cntQ[MAXN];          // working in-degree counter for the topological sweep
long long invv[MAXM + 5];// modular inverses of 1 .. m+1
long long acc[MAXN];     // sum of S(u) over already processed in-arcs u -> v
long long Sv[MAXN];      // S(v)
int que[MAXN];           // topological queue

char ibuf[1 << 20];
size_t ipos = 0, ilen = 0;

int gc(void) {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

int readInt(void) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int s = 0;
    while (c >= '0' && c <= '9') {
        s = s * 10 + (c - '0');
        c = gc();
    }
    return s;
}

}  // namespace

int main(void) {
    n = readInt();
    m = readInt();
    xs = readInt();
    ys = readInt();
    if (n < 1) { fputs("0\n", stdout); return 0; }

    for (int i = 0; i <= n; ++i) head[i] = -1;
    for (int i = 0; i <= n; ++i) indegG[i] = 0;
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int u = readInt();
        int v = readInt();
        if (u < 1 || u > n || v < 1 || v > n) continue;  // defensive, data is valid
        eto[ecnt] = v;
        enxt[ecnt] = head[u];
        head[u] = ecnt;
        ++ecnt;
        ++indegG[v];
    }

    // Modular inverses 1 .. m+1 (only values up to max in-degree are needed).
    int lim = m + 1;
    if (lim > MAXM + 2) lim = MAXM + 2;
    for (int i = 0; i <= lim; ++i) invv[i] = 0;
    invv[1] = 1;
    for (int i = 2; i <= lim; ++i) {
        invv[i] = (MOD - (MOD / i) * invv[MOD % i] % MOD) % MOD;
    }

    // Case y == 1: the new arc is an in-arc of vertex 1, which no arborescence
    // uses, so the count is the DAG count prod_{v != 1} deg(v).
    if (ys == 1) {
        long long total = 1 % MOD;
        for (int v = 2; v <= n; ++v) total = total * (long long)indegG[v] % MOD;
        printf("%lld\n", total);
        return 0;
    }

    // deg'(v) = deg(v) + [v == y].
    for (int v = 0; v <= n; ++v) degP[v] = indegG[v];
    ++degP[ys];
    long long total = 1 % MOD;                 // T = prod_{v = 2..n} deg'(v)
    for (int v = 2; v <= n; ++v) total = total * (long long)degP[v] % MOD;
    if (total == 0) {                          // some deg'(v) == 0: no tree at all
        fputs("0\n", stdout);
        return 0;
    }

    // One topological sweep of G, accumulating S on the fly.  S(v) is finalised
    // exactly when the last in-arc of v has been relaxed, i.e. when cntQ[v]
    // drops to 0, which is also the moment v enters the queue.
    for (int v = 0; v <= n; ++v) {
        cntQ[v] = indegG[v];
        acc[v] = 0;
        Sv[v] = 0;
    }
    int qh = 0, qt = 0;
    Sv[1] = 0;                                 // vertex 1 has no in-arc
    for (int v = 2; v <= n; ++v) {
        if (cntQ[v] != 0) continue;
        long long s = (v == ys) ? 1LL : 0LL;
        Sv[v] = s * invv[degP[v]] % MOD;
        que[qt++] = v;
    }
    que[qt++] = 1;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            acc[v] += Sv[u];
            if (acc[v] >= MOD) acc[v] -= MOD;
            --cntQ[v];
            if (cntQ[v] == 0) {
                long long s = acc[v] + ((v == ys) ? 1LL : 0LL);
                if (s >= MOD) s -= MOD;
                Sv[v] = s * invv[degP[v]] % MOD;
                que[qt++] = v;
            }
        }
    }

    long long bad = total * Sv[xs] % MOD;
    long long ans = total - bad;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
