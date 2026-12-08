// LibreOJ 10095  "Yi Ben Tong 3.5 Exercise 3" Spy Network
//
// ---------------------------------------------------------------------------
// TASK
//   n spies, numbered 1..n.  p bribable spies, each with a price (>= 0).
//   r facts  (a, b):  spy a holds evidence against spy b, so a can expose b.
//   Bribing spy a lets us arrest a, and then every spy reachable from a via the
//   "can expose" relation is arrested too (arrested spy -> its evidence -> new
//   arrests, transitively).
//   Print "YES" and the minimum total bribe money if every spy can be
//   controlled, otherwise "NO" and the smallest-numbered spy that can never be
//   controlled.
//   1 <= n <= 3000, 1 <= p <= n, 1 <= r <= 8000, every price in [0, 20000],
//   1000 ms / 512 MiB.
//
// ---------------------------------------------------------------------------
// MODEL
//   Directed graph G, edge a -> b for the fact (a, b).  "Reachable from a"
//   means "controlled after bribing a".  Let B = set of bribable spies and
//   price[a] its price.  If we bribe a set X, the controlled set is
//   Cont(X) = union_{x in X} Reach(x), and the cost is sum_{x in X} price[x].
//
//   L1 (propagation).  Spy v is controlled by bribing X  <=>  some x in X has a
//       directed path x ->* v.
//       Proof.  (<=) A path x = u0 -> u1 -> ... -> uk = v is exactly a chain of
//       exposures: x is arrested by the bribe, then u1 by u0, ..., v by u(k-1);
//       induction on k.  (=>) Look at the time each spy is arrested; the spy
//       that exposed v has a path from some bribed spy to itself, prepend the
//       edge to get a path to v; induction on the arrest time.  So Cont(X) is
//       determined by reachability alone.
//
//   Condense the SCCs of G into the DAG D (one node per SCC, edges between
//   different SCCs).  Inside one SCC all spies reach each other, so they are
//   controlled together; call an SCC "paid" when it contains a bribed spy.
//
//   L2 (feasibility).  All spies can be controlled  <=>  every source SCC of D
//       (in-degree 0) contains at least one bribable spy.
//       Proof.  (=>) Let C be a source SCC.  No edge of G enters C from another
//       SCC, so a path that starts outside C can never enter C (entering would
//       need an edge whose head is in C and whose tail is outside C).  By L1 the
//       bribe set must therefore contain a spy of C itself.  (<=) In a finite
//       DAG walking backwards along in-edges stops at a source, so every SCC is
//       reachable from some source SCC; bribing one spy per source SCC controls
//       every source SCC, hence every SCC, hence every spy.
//
//   L3 (minimum price, feasible case).  min total = sum over source SCCs C of
//       (minimum price inside C).
//       Proof.  Lower bound: by the (=>) half of L2 every source SCC must
//       contain a bribed spy, and one bribe can serve only its own SCC, so the
//       cost is at least the sum of the per-source-SCC minima.  Upper bound:
//       bribe exactly one minimum-price spy in every source SCC -- the (<=) half
//       of L2 says this controls everything.  Hence equality.
//       (Bribing spies outside the source SCCs is only ever wasted money: it is
//       not needed for the upper bound, and the lower bound does not depend on
//       it.  So the optimum never uses them.)
//
//   L4 (answer for the NO case).  When the instance is infeasible, the spies
//       that can NEVER be controlled are exactly those not reachable from any
//       bribable spy, so the required output is the smallest index among them.
//       Proof.  (<=) If v is reachable from a bribable spy b, bribing b alone
//       controls v by L1, so v is controllable and must not be reported.
//       (=>) If no bribable spy reaches v then by L1 no bribe set X (a subset of
//       the bribable spies) controls v.  Finally this set is non-empty whenever
//       the instance is infeasible: a source SCC without a bribable spy contains
//       no spy reachable from a bribable spy (same argument as in L2), and it is
//       non-empty, so a smallest index exists.
//       Note this is NOT "the smallest member of an unbribable source SCC":
//       spies deeper down may also be unreachable and carry a smaller number,
//       which is why the code runs a real multi-source reachability from ALL
//       bribable spies instead of looking at the source SCCs only.
//
// ---------------------------------------------------------------------------
// ALGORITHM
//   1. Read n, p pairs (spy, price) -- keeping the minimum price if a spy is
//      listed twice -- then r pairs (a, b) -> edge a -> b.
//   2. Tarjan SCC (ITERATIVE, see below) -> comp[v], compCnt.
//   3. compMin[c] = min price of a bribable spy in c, INF if none.
//      indeg[c] = number of condensation edges entering c (edges inside one SCC
//      are skipped when counting, so only real condensation edges count).
//   4. For every source SCC (indeg == 0): if compMin == INF, the instance is
//      infeasible -> go to 6.
//   5. Feasible: answer = sum of compMin over source SCCs, print YES + answer.
//   6. Infeasible: multi-source BFS from every bribable spy, then print NO and
//      the smallest spy that was never visited.
//   Complexity O(n + m) time, O(n + m) memory; m <= 8000, n <= 3000.
//
// NO SILENT CLAMPING: nothing is clamped.  compMin is INF only as an "absent"
//   marker and is never added into the sum (the code branches to the NO case
//   first).  The sum is long long: at most 3000 * 20000 = 6e7, well inside int,
//   but long long removes any doubt.
//
// NO RECURSION: Tarjan is written with explicit stacks.  Recursion depth would
//   be up to n = 3000 on a path, which is safe in practice but not under
//   ASan (each frame gets redzones); the iterative version removes the hazard
//   completely and keeps the ASan run meaningful.
//
// NO FLOATING POINT / NO MODULAR ARITHMETIC: only integer sums, so the
//   "<cmath> for math functions" rule and the "no inverse modulo a composite
//   modulus" rule cannot apply; there is no modulus at all here.
//
// PURE ASCII: every byte is ASCII (LOJ's editor path mangles non-ASCII), checked
//   with a byte-wise scan; compiled as C++14 with g++ -std=c++14 -O2.
//
// ---------------------------------------------------------------------------
// COVERAGE TABLE (no official subtasks: judgeInfo.subtasks == null, one task)
//   case                                        expected                 checked
//   ------------------------------------------- ------------------------ --------
//   one SCC, some spy bribable                  YES, min price in it     sample
//   one SCC, nobody bribable (p=0-ish)          NO, 1                    hand
//   n isolated spies (r edges may be sparse)    YES iff all bribable     hand
//   several source SCCs, all bribable           YES, sum of minima       hand
//   one source SCC with no bribable             NO, smallest unreachable hand
//   price 0 everywhere                          YES, 0                   hand
//   duplicate (spy, price) lines                min of the prices        hand
//   spy listed twice with different prices      min of the prices        hand
//   self-loop / duplicate edges                 ignored by condensation  hand
//   n = 3000 path, r = 2999                     deep graph, iterative    ASan
//   max sizes (n=3000, r=8000, p=3000)          within 1000 ms           timing
//
// ---------------------------------------------------------------------------
// SELF-CHECK (all run on this exact file, harness: work/easy/loj10095_verify.py)
//   1. official sample -> "YES" / 512.  OK
//   2. exhaustive: EVERY graph x EVERY price assignment (none / 0 / 5) for
//      n = 2 and n = 3 -> 13968 cases, 0 mismatches against the brute-force
//      "try every subset of bribable spies" oracle.
//   3. random n = 4..8 (incl. duplicate price lines): 600 cases, 0 mismatches.
//   4. ASan+UBSan (n=3000 path, 3000-ring, 8000 random edges, all/one bribable):
//      6/6 clean, no sanitizer diagnostic.
//   5. mutations: M1 (sum every SCC), M2 (last price instead of cheapest),
//      M3 (no feasibility check), M4 (NO-case BFS only from source SCCs),
//      M5 (edges reversed) -> all CAUGHT; M6 (equivalent rewrite of the low[]
//      update) -> 0 failures, i.e. the control passes as it must.
//      Negative control: unmutated file -> 132 cases, 0 failures.
//   6. timing at n=3000 / r=8000 / p=3000: 0.005-0.013 s per run (limit 1000 ms).
// ---------------------------------------------------------------------------

#include <cstdio>
#include <vector>
#include <queue>

using namespace std;

static const int MAXN = 3005;
static const int INF = 1000000007;   // "no bribable spy here" marker, never summed

static vector<int> adj[MAXN];

// --- Tarjan, iterative ------------------------------------------------------
static int dfn[MAXN], low[MAXN], comp[MAXN];
static int tarStk[MAXN], tarTop;        // Tarjan's vertex stack
static bool onStk[MAXN];
static int frame[MAXN], frameTop;       // explicit DFS call stack
static int nextEdge[MAXN];              // per-vertex edge cursor
static int timerCnt, compCnt;

static void tarjanAll(int n) {
    for (int root = 1; root <= n; ++root) {
        if (dfn[root]) continue;
        dfn[root] = low[root] = ++timerCnt;
        nextEdge[root] = 0;
        tarStk[tarTop++] = root;
        onStk[root] = true;
        frame[frameTop++] = root;
        while (frameTop > 0) {
            int u = frame[frameTop - 1];
            if (nextEdge[u] < (int)adj[u].size()) {
                int v = adj[u][nextEdge[u]++];
                if (dfn[v] == 0) {
                    dfn[v] = low[v] = ++timerCnt;
                    nextEdge[v] = 0;
                    tarStk[tarTop++] = v;
                    onStk[v] = true;
                    frame[frameTop++] = v;
                } else if (onStk[v] && dfn[v] < low[u]) {
                    low[u] = dfn[v];
                }
            } else {
                --frameTop;
                if (low[u] == dfn[u]) {
                    ++compCnt;
                    for (;;) {
                        int w = tarStk[--tarTop];
                        onStk[w] = false;
                        comp[w] = compCnt;
                        if (w == u) break;
                    }
                }
                if (frameTop > 0) {
                    int p = frame[frameTop - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                }
            }
        }
    }
}

int main() {
    int n = 0, p = 0, r = 0;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> price(n + 1, INF);          // min price of a bribable spy
    vector<char> bribable(n + 1, 0);
    if (scanf("%d", &p) != 1) return 0;
    for (int i = 0; i < p; ++i) {
        int id = 0, c = 0;
        if (scanf("%d %d", &id, &c) != 2) return 0;
        if (id < 1 || id > n) continue;      // defensive only
        bribable[id] = 1;
        if (c < price[id]) price[id] = c;    // duplicate lines: keep the minimum
    }
    if (scanf("%d", &r) != 1) return 0;
    for (int i = 0; i < r; ++i) {
        int a = 0, b = 0;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        if (a < 1 || a > n || b < 1 || b > n) continue;   // defensive only
        adj[a].push_back(b);                 // "a holds evidence" -> a -> b
    }

    tarjanAll(n);

    vector<int> compMin(compCnt + 1, INF);
    for (int v = 1; v <= n; ++v)
        if (bribable[v] && price[v] < compMin[comp[v]]) compMin[comp[v]] = price[v];

    // in-degree of the condensation DAG (edges inside an SCC are skipped)
    vector<int> indeg(compCnt + 1, 0);
    for (int u = 1; u <= n; ++u)
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i];
            if (comp[u] != comp[v]) ++indeg[comp[v]];
        }

    bool feasible = true;
    long long total = 0;
    for (int c = 1; c <= compCnt; ++c) {
        if (indeg[c] != 0) continue;         // only source SCCs must be bribed
        if (compMin[c] >= INF) { feasible = false; break; }
        total += compMin[c];
    }

    if (feasible) {
        printf("YES\n%lld\n", total);
        return 0;
    }

    // Infeasible: report the smallest spy that no bribable spy can reach (L4).
    vector<char> seen(n + 1, 0);
    queue<int> q;
    for (int v = 1; v <= n; ++v)
        if (bribable[v] && !seen[v]) { seen[v] = 1; q.push(v); }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i];
            if (!seen[v]) { seen[v] = 1; q.push(v); }
        }
    }
    int ans = 0;
    for (int v = 1; v <= n; ++v)
        if (!seen[v]) { ans = v; break; }
    printf("NO\n%d\n", ans);
    return 0;
}
