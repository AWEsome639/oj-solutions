// LibreOJ #2236 "Squirrel's New Home" (JLOI2014, Chinese title: Song Shu De
// Xin Jia).  displayId 2236 == API problemId 2236 (no drift), 1000 ms,
// 256 MiB, checker = lines, samples = 1, no subtasks, no file IO, n <= 3e5.
// Statistics (queryProblemSet, 2026-12-07): AC 492 / SUB 1015.
// This account has zero submissions on this problem:
//   querySubmission(problemId=2236, submitter="Andrew_Oscar") -> [].
//
// PROBLEM
//   A tree on n rooms.  A guide asks the visitor to go a_1, then a_2, ...,
//   then a_n.  Walking from a_i to a_{i+1} he follows the unique simple path.
//   He eats one candy every time he WALKS INTO a room.  The last arrival,
//   at the restaurant a_n, needs no candy.  For every room print the number
//   of candies to place there.
//
// ---------------------------------------------------------------------------
// MODEL
// ---------------------------------------------------------------------------
// Let P_i be the vertex set of the path a_i -> a_{i+1} for i = 1..n-1 and
// let c[v] = #{ i : v in P_i }  (how many legs pass through v).
//
// Claim: the answer is  ans[v] = c[v] - (number of occurrences of v in
// a_2, a_3, ..., a_n).
//
// Proof.  Fix a room v and look at the walk leg by leg.
//   * A leg i "walks into" v exactly when v is on P_i and v != a_i (the
//     start of the leg was already reached by the previous leg).
//   * The visitor also stands at a_1 before the walk starts and takes one
//     candy there (the official sample forces this: room 1 has answer 1
//     while leg 1 only passes it as its start).
//   * The final arrival at a_n is the restaurant and takes no candy.
// Hence for v != a_1:
//     ans[v] = c[v] - #{i in [1,n-1] : a_i = v} - [v = a_n]
//            = c[v] - #{i in [2,n]   : a_i = v},
// because v != a_1 makes the two occurrence counts differ by exactly the
// indicator [v = a_n].
// For v = a_1 the same computation gives
//     1 + c[v] - #{i in [1,n-1] : a_i = v} - [v = a_n].
// If a_n != v this equals c[v] - #{i in [2,n] : a_i = v}; if a_n = v then
// #{i in [1,n-1] : a_i = v} = #{i in [2,n] : a_i = v} (both drop one copy
// of v) and the extra "+1 - [v = a_n]" cancels.  So the single formula
//     ans[v] = c[v] - occ_{2..n}[v]
// is correct for every room (repeated rooms in the guide are allowed).
//
// ---------------------------------------------------------------------------
// c[v] VIA TREE DIFFERENCE + LCA
// ---------------------------------------------------------------------------
// For one leg (u, v) with l = LCA(u, v) and p = parent(l) (0 for the root):
//     add[u] += 1, add[v] += 1, add[l] -= 1, add[p] -= 1.
// Summing add over the subtree of x yields exactly the number of legs whose
// path contains x: the two +1 at the ends propagate up to l and cancel the
// -1 placed at l, while the -1 at p stops the contribution from climbing
// above the path.  Doing this for all n-1 legs and then summing bottom-up
// gives c[] in O(n) after the LCAs.
//
// LCA uses binary lifting: up[k][x] = 2^k-th ancestor of x (up[k][0] = 0),
// O(log n) per query, O(n log n) preprocessing.
//
// Total complexity: O(n log n) time, O(n log n) memory (24 MB for the lift
// table at n = 3e5, well inside 256 MiB).  No recursion is used, so a
// 300000-long chain cannot overflow the stack.
//
// ---------------------------------------------------------------------------
// WHY THE DIFFERENCE ARRAY IS EXACT (no floating point, no clamping)
// ---------------------------------------------------------------------------
// All values are integers; c[v] <= n-1 <= 299999 and the subtraction
// occ_{2..n}[v] <= n-1, so every intermediate fits comfortably in int
// (even in short, but int is used).  Nothing is clamped or truncated.

#include <cstdio>
#include <cstring>

static const int MAXN = 300000 + 5;
static const int LOG = 20; /* 2^19 > 3e5, 20 levels are plenty */

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN];
static int ecnt = 0;

static void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

static int n;
static int a[MAXN];
static int par[MAXN], dep[MAXN];
static int ord[MAXN], ocnt = 0; /* BFS order: parents before children */
static int q[MAXN];
static int up[LOG][MAXN];
static int diffv[MAXN];

/* Fast input: fread buffer, robust on tiny/truncated input. */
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

static int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return 0;
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = gc();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x * sign;
}

static int lca(int u, int v) {
    if (dep[u] < dep[v]) {
        int t = u;
        u = v;
        v = t;
    }
    int d = dep[u] - dep[v];
    for (int k = 0; k < LOG; ++k)
        if ((d >> k) & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return par[u];
}

int main() {
    n = readInt();
    for (int i = 1; i <= n; ++i) a[i] = readInt();
    for (int i = 1; i < n; ++i) {
        int x = readInt();
        int y = readInt();
        addEdge(x, y);
        addEdge(y, x);
    }

    /* Root the tree at 1; BFS order keeps every parent before its child. */
    memset(par, 0, sizeof(par));
    memset(dep, 0, sizeof(dep));
    int qh = 0, qt = 0;
    q[qt++] = 1;
    par[1] = 0;
    dep[1] = 0;
    while (qh < qt) {
        int u = q[qh++];
        ord[ocnt++] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            q[qt++] = v;
        }
    }

    /* up[0][x] = parent; up[k][0] = 0 keeps the sentinel stable. */
    for (int v = 0; v <= n; ++v) up[0][v] = par[v];
    for (int k = 1; k < LOG; ++k)
        for (int v = 0; v <= n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];

    /* Tree difference over every leg a_i -> a_{i+1}. */
    for (int i = 1; i < n; ++i) {
        int u = a[i], v = a[i + 1];
        int l = lca(u, v);
        ++diffv[u];
        ++diffv[v];
        --diffv[l];
        if (par[l]) --diffv[par[l]];
    }

    /* Bottom-up subtree sums: diffv[x] becomes c[x]. */
    for (int i = ocnt - 1; i >= 0; --i) {
        int u = ord[i];
        if (par[u]) diffv[par[u]] += diffv[u];
    }

    /* Each occurrence of a room in a_2..a_n loses one candy: the visitor
     * was already there when the previous leg ended. */
    for (int i = 2; i <= n; ++i) --diffv[a[i]];

    char obuf[1 << 16];
    int olen = 0;
    for (int v = 1; v <= n; ++v) {
        if (olen > (1 << 16) - 16) {
            fwrite(obuf, 1, olen, stdout);
            olen = 0;
        }
        int x = diffv[v];
        if (x == 0) {
            obuf[olen++] = '0';
        } else {
            if (x < 0) { /* cannot happen for a valid input; kept explicit */
                obuf[olen++] = '-';
                x = -x;
            }
            char tmp[12];
            int tl = 0;
            while (x > 0) {
                tmp[tl++] = (char)('0' + x % 10);
                x /= 10;
            }
            while (tl > 0) obuf[olen++] = tmp[--tl];
        }
        obuf[olen++] = '\n';
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
