// ===========================================================================
// LOJ 10092  "Yi Ben Tong 3.5 Example 2" Max Semi-Connected Subgraph   (ZJOI 2007)
// ---------------------------------------------------------------------------
// Statement (abridged, full text in work/easy/loj10092_statement.md):
//   A digraph G = (V,E) is semi-connected iff for every pair u,v in V there is
//   a directed path u->v or v->u.  An induced subgraph G' = (V',E') keeps all
//   edges whose BOTH endpoints are in V'.  Among all induced subgraphs that are
//   semi-connected, let K = the maximum number of vertices, and let C = the
//   number of different such subgraphs (counted by VERTEX SET) with |V'| = K.
//   Print K on line 1 and C mod X on line 2.
//   Constraints: 1 <= N <= 1e5, 1 <= M <= 1e6, X <= 1e8 (X >= 1).
//   Sample: 6 6 20070603 / edges 1 2, 2 1, 1 3, 2 4, 5 6, 6 4  ->  3 / 3.
//   judgeInfo: timeLimit 1000 ms, memoryLimit 512 MiB, checker lines,
//              NO fileIo field => standard stdin/stdout (checked, rule 385).
//
// ---------------------------------------------------------------------------
// THEORY.  Let D be the condensation of G (SCCs as nodes, weight w(c)=|c|).
//
// Lemma 1 (need).  If S (a vertex set) induces a semi-connected subgraph, then
//   the SCCs touched by S are pairwise comparable by reachability in G.
//   Proof.  Take u in C1 ^ S, v in C2 ^ S.  Semi-connectedness gives a path
//   inside G[S] between them, which is also a path in G, so C1 <= C2 or
//   C2 <= C1.                                                        QED
//   Hence the touched SCCs can be sorted C_1 < C_2 < ... < C_t.
//
// Lemma 2 (need, the key step).  For such a sorted chain, consecutive SCCs
//   C_i, C_{i+1} must be joined by a DIRECT condensation edge.
//   Proof.  Suppose not.  Pick u in C_i ^ S, v in C_{i+1} ^ S.  Because
//   C_i < C_{i+1} and v cannot reach u, semi-connectedness forces a path
//   u = z_0 -> z_1 -> ... -> z_r = v with every z_j in S.  Walk the path and
//   look at the first index where the SCC changes: that step is an edge
//   C_i -> C_m.  If C_m = C_{i+1} we have the direct edge (contradiction).
//   Otherwise C_i < C_m < C_{i+1} and C_m is touched by S, contradicting that
//   C_i and C_{i+1} are consecutive.                                  QED
//
// Lemma 3 (sufficiency).  If C_1 -> C_2 -> ... -> C_t is a path in D (direct
//   edges), the union U of those SCCs induces a semi-connected subgraph.
//   Proof.  For u in C_i, v in C_j, i<j: go inside C_i (strongly connected)
//   to the tail of the edge C_i->C_{i+1}, cross, repeat inside each C_{i+1},
//   ... , then inside C_j to v.  Every intermediate vertex lies in U.  QED
//
// Lemma 4 (maximal sets are full SCC unions).  By Lemmas 1+2 a maximum S has
//   a touched chain with direct consecutive edges; by Lemma 3 the full union
//   of the touched SCCs is semi-connected and is at least as large.  So some
//   optimum is a full union, and no smaller set beats it.             QED
//
// Theorem.  K = maximum total weight over all paths of D, and C = number of
//   paths of D whose total weight is K.
//   Proof.  ">=" Lemma 3 + Lemma 4: full unions of paths are feasible.
//   "<=" Lemma 4: every optimum is a full union of a chain with direct
//   consecutive edges, i.e. exactly the vertex set of a path of D.
//   The map path -> vertex set is injective: a path's vertex sequence is
//   forced by the reachability order of its set (D is a DAG).  Hence the two
//   counts coincide, and weight = vertex count.                       QED
//
// CONSEQUENCE (the classic trap): the condensation has PARALLEL EDGES, e.g.
//   C1 = {1,2} (1->2,2->1), C2 = {3,4} (3->4,4->3), plus edges 1->3 and 2->4.
//   Without deduplicating them the path count doubles: C would be 2 instead
//   of the true 1.  So the condensation edges must be deduplicated (this file
//   sorts and uniques 64-bit keys; see lines marked "DEDUP").
//
// MODULAR ARITHMETIC (rule 379): X is an arbitrary integer <= 1e8, NOT
//   necessarily prime.  The DP only ADDS and COMPARES counts, so no modular
//   inverse is ever needed and no division is ever taken.  Values stay below
//   X <= 1e8, sums below 2e8, all inside 32-bit signed range; no clamp.
//
// SUBTASK COVERAGE TABLE
//   | stated bound                     | covered by                        |
//   |----------------------------------|-----------------------------------|
//   | 20%  N <= 18                     | general algorithm; also the brute- |
//   |                                  | force oracle used in random tests  |
//   | 60%  N <= 1e4                    | general algorithm (same path)      |
//   | 100% N <= 1e5, M <= 1e6, X<=1e8  | iterative Kosaraju + iterative DFS |
//   |                                  | (no recursion => no stack limit)   |
//   Extra corner cases checked by hand / by the harness:
//     * X = 1                        -> C mod 1 = 0, K still correct
//     * M = 1 with a self loop a == b-> K = 1, C = 1 mod X
//     * whole graph one SCC          -> K = N, C = 1 mod X
//     * DAG chain                    -> K = N, C = 1 mod X
//     * parallel condensation edges  -> must count 1 (see CONSEQUENCE above)
//
// COMPLEXITY.  Time O(N + M + M log M) (the log M term is the edge dedupe
//   sort; everything else is linear).  Memory O(N + M).  At N=1e5, M=1e6 this
//   is roughly 30 MB and well under the 1000 ms limit.
//
// Rule 377: pure ASCII source, no locale-dependent output.
// Rule 10: no "int >> b" anywhere, so no shift-UB.
// Rule 7 : no silent clamp: X is used as given (X >= 1 is a stated bound).
// ===========================================================================

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

static const int MAXN = 100005;
static const int MAXM = 1000005;

static int n, m, X;

// ------------------------------- fast input --------------------------------
static char ibuf[1 << 22];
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
    if (c == -1) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

// ------------------------------- storage -----------------------------------
// G and its transpose, forward-star adjacency.  Edge index in [0, m), -1 = end.
static int headG[MAXN], headR[MAXN];
static int toG[MAXM], nxtG[MAXM];
static int toR[MAXM], nxtR[MAXM];

// condensation (built after dedupe)
static int headC[MAXN], toC[MAXM], nxtC[MAXM];
static int indeg[MAXN];

static int comp[MAXN];     // SCC id of each vertex, in [0, kcomp)
static int weight[MAXN];   // number of vertices in SCC c
static int order[MAXN];    // vertices by DFS finish time
static char vis[MAXN];
static int stk[MAXN], eptr[MAXN], que[MAXN];
static long long keys[MAXM];

// DP over the condensation DAG
static int dpS[MAXN];      // max total weight of a path ending at c
static int dpC[MAXN];      // number of such paths, modulo X

int main() {
    n = readInt();
    m = readInt();
    X = readInt();

    // Index 0 is initialised as well: the statement only uses vertices 1..N,
    // but leaving the head of slot 0 at its zero-initialised value 0 would let
    // a stray vertex-0 edge build a cyclic "next" chain (hang).  Cheap, and it
    // keeps every out-of-range edge harmless instead of fatal.
    for (int i = 0; i <= n; ++i) {
        headG[i] = -1;
        headR[i] = -1;
        vis[i] = 0;
        comp[i] = -1;
    }
    for (int i = 0; i < m; ++i) {
        int a = readInt();
        int b = readInt();
        toG[i] = b; nxtG[i] = headG[a]; headG[a] = i;   // a -> b
        toR[i] = a; nxtR[i] = headR[b]; headR[b] = i;   // b -> a in G^T
    }

    // ---- Kosaraju pass 1: finish order of G, iterative (no recursion) ------
    int on = 0;
    for (int s = 1; s <= n; ++s) {
        if (vis[s]) continue;
        int sp = 0;
        stk[sp++] = s;
        vis[s] = 1;
        eptr[s] = headG[s];
        while (sp > 0) {
            int v = stk[sp - 1];
            int e = eptr[v];
            while (e != -1 && vis[toG[e]]) e = nxtG[e];
            eptr[v] = e;   // remember the scan point: keeps pass 1 O(N+M) total
            if (e == -1) {
                order[on++] = v;
                --sp;
            } else {
                eptr[v] = nxtG[e];
                int w = toG[e];
                vis[w] = 1;
                eptr[w] = headG[w];
                stk[sp++] = w;
            }
        }
    }

    // ---- Kosaraju pass 2: SCC labelling on G^T, in reverse finish order ----
    // (BFS instead of DFS: shorter, and the component order it produces is a
    //  topological order of D, but the DP below still runs an explicit Kahn
    //  topological sort so correctness never depends on that property.)
    int kcomp = 0;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        if (comp[v] != -1) continue;
        int qh = 0, qt = 0;
        que[qt++] = v;
        comp[v] = kcomp;
        while (qh < qt) {
            int u = que[qh++];
            for (int e = headR[u]; e != -1; e = nxtR[e]) {
                int w = toR[e];
                if (comp[w] == -1) {
                    comp[w] = kcomp;
                    que[qt++] = w;
                }
            }
        }
        ++kcomp;
    }

    for (int c = 0; c < kcomp; ++c) {
        weight[c] = 0;
        headC[c] = -1;
        indeg[c] = 0;
    }
    for (int v = 1; v <= n; ++v) ++weight[comp[v]];

    // ---- DEDUP: collect condensation pairs as 64-bit keys, sort, unique ----
    // Self loops (same SCC) are dropped.  Key = comp[u] * kcomp + comp[v] fits
    // in 64 bits since kcomp <= 1e5.  Parallel edges MUST be removed: they
    // would multiply the path count (see CONSEQUENCE in the header).
    int nk = 0;
    for (int u = 1; u <= n; ++u) {
        int cu = comp[u];
        for (int e = headG[u]; e != -1; e = nxtG[e]) {
            int cv = comp[toG[e]];
            if (cu != cv) keys[nk++] = (long long)cu * kcomp + cv;
        }
    }
    std::sort(keys, keys + nk);
    int nu = 0;                                  // number of unique edges
    long long prev = -1;
    for (int i = 0; i < nk; ++i) {
        if (i == 0 || keys[i] != prev) {
            int cu = (int)(keys[i] / kcomp);
            int cv = (int)(keys[i] % kcomp);
            toC[nu] = cv;
            nxtC[nu] = headC[cu];
            headC[cu] = nu;
            ++indeg[cv];
            ++nu;
            prev = keys[i];
        }
    }

    // ---- Kahn topological order of D, DP in the same sweep ----------------
    // dpS[c] starts at weight[c] with dpC[c] = 1 (the path that starts at c).
    // Relaxing c -> d in topological order keeps dpS final when c is popped.
    for (int c = 0; c < kcomp; ++c) {
        dpS[c] = weight[c];
        dpC[c] = (X > 1) ? 1 : 0;   // exactly 1 mod X for X >= 1 (no clamp)
    }
    int qh = 0, qt = 0;
    for (int c = 0; c < kcomp; ++c)
        if (indeg[c] == 0) que[qt++] = c;
    int K = 0;
    while (qh < qt) {
        int c = que[qh++];
        if (dpS[c] > K) K = dpS[c];
        for (int e = headC[c]; e != -1; e = nxtC[e]) {
            int d = toC[e];
            int cand = dpS[c] + weight[d];
            if (cand > dpS[d]) {
                dpS[d] = cand;
                dpC[d] = dpC[c];
            } else if (cand == dpS[d]) {
                int s = dpC[d] + dpC[c];       // < 2e8, no overflow
                if (s >= X) s -= X;
                dpC[d] = s;
            }
            if (--indeg[d] == 0) que[qt++] = d;
        }
    }

    // K was finalised when each node was popped, so it is the true maximum.
    // Sum the counts of all paths of weight K; a path of weight K ends at some
    // node c with dpS[c] == K (and every such node's dpC counts weight-K paths
    // ending there, because dpS[c] is the max weight ending at c).
    int C = 0;
    for (int c = 0; c < kcomp; ++c) {
        if (dpS[c] == K) {
            C += dpC[c];
            if (C >= X) C -= X;
        }
    }

    printf("%d\n%d\n", K, C);
    return 0;
}
