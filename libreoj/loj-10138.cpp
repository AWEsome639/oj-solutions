/*
 * LOJ #10138  "Yi Ben Tong 4.5 Example 1" Statistics on a Tree
 * Original: ZJOI 2008
 *
 * Problem: tree with n nodes and a value w[u]. Operations on a tree:
 *   CHANGE u t   : set value of u to t
 *   QMAX u v     : maximum value on the simple path u..v (inclusive)
 *   QSUM u v     : sum of values on the simple path u..v (inclusive)
 * Constraints: n <= 3e4, q <= 2e5, every value stays in [-30000,30000].
 * Input/output: standard IO, checker "lines", no subtasks.
 *
 * Algorithm: Heavy-Light Decomposition + iterative segment tree.
 *
 * Why it is correct:
 *  1) The BFS/DFS order fix parent/depth. Processing that order backwards
 *     computes subtree sizes, and heavy[u] is the child of u with the
 *     largest subtree (or 0 if u is a leaf).
 *  2) Heavy-light decomposition starts a new chain exactly at the root and
 *     at every node that is not the heavy child of its parent. Walking
 *     down heavy edges from a chain head assigns consecutive dfn values,
 *     hence every heavy chain is a contiguous segment of the dfn array and
 *     dfn[top[x]] <= dfn[x] for every x on it.
 *  3) For a path u..v, while top[u] != top[v] we lift the endpoint whose
 *     chain top is deeper. The lifted part [dfn[top[u]], dfn[u]] is a whole
 *     suffix of that chain and lies completely on the path; its removal
 *     moves u to parent[top[u]]. The number of such lifts is O(log n),
 *     because each lift either moves to a strictly shallower chain whose
 *     subtree size at least doubles. When both endpoints share a chain,
 *     the remaining part is [dfn[shallower], dfn[deeper]] (contiguous).
 *  4) The segment tree stores (max, sum) and the combine operation
 *     (max of maxima, sum of sums) is associative, so each range query is
 *     exact. Ranges never overlap and cover the path exactly, so the
 *     reported max/sum are the true ones. A point update rewrites one leaf
 *     and recomputes O(log n) ancestors, keeping every value consistent.
 *
 * Complexity: O((n + q) log^2 n) time, O(n) memory.
 *
 * Edge cases checked: n = 1 (no edges), q = 0, negative values (leaf max
 * initialized to a very negative sentinel), CHANGE to a negative value,
 * u = v, path crossing many chains, chain-shaped and star-shaped trees.
 *
 * ASCII only, standard IO.
 */
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 30005;
static const long long NEG = -(1LL << 60);

int n;
vector<int> adj[MAXN];
int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int top[MAXN], dfn[MAXN], rnk[MAXN], timer;
long long w[MAXN];
int order_[MAXN];

int base;
vector<long long> segMax, segSum;

/* ---------- fast input ---------- */
static char ibuf[1 << 20];
static int ilen = 0, ipos = 0;

static inline int gc(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static bool readInt(long long &x) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = neg ? -v : v;
    return true;
}

static void readWord(char *s) {
    int c = gc();
    while (c != -1 && !isalpha(c)) c = gc();
    int i = 0;
    while (c != -1 && isalpha(c)) { s[i++] = (char)c; c = gc(); }
    s[i] = 0;
}

/* ---------- segment tree, 1-indexed positions ---------- */
static void segInit(int m) {
    base = 1;
    while (base < m) base <<= 1;
    segMax.assign(2 * base, NEG);
    segSum.assign(2 * base, 0LL);
}

static void segSet(int pos, long long val) {
    int i = base + pos - 1;
    segMax[i] = val;
    segSum[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        segMax[i] = max(segMax[i << 1], segMax[i << 1 | 1]);
        segSum[i] = segSum[i << 1] + segSum[i << 1 | 1];
    }
}

/* query [l, r], 1-indexed inclusive; writes max and sum */
static void segQuery(int l, int r, long long &rm, long long &rs) {
    int L = l + base - 1;
    int R = r + base - 1;
    rm = NEG;
    rs = 0;
    while (L <= R) {
        if (L & 1) {
            if (segMax[L] > rm) rm = segMax[L];
            rs += segSum[L];
            ++L;
        }
        if (!(R & 1)) {
            if (segMax[R] > rm) rm = segMax[R];
            rs += segSum[R];
            --R;
        }
        L >>= 1;
        R >>= 1;
    }
}

int main(void) {
    if (!readInt(w[0])) return 0;
    n = (int)w[0];

    for (int i = 1; i <= n - 1; ++i) {
        long long a, b;
        readInt(a);
        readInt(b);
        adj[(int)a].push_back((int)b);
        adj[(int)b].push_back((int)a);
    }

    for (int i = 1; i <= n; ++i) readInt(w[i]);

    /* BFS order: parent and depth, no recursion (n can be 3e4 deep). */
    int cnt = 0;
    order_[cnt++] = 1;
    par[1] = 0;
    dep[1] = 0;
    for (int i = 0; i < cnt; ++i) {
        int u = order_[i];
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            order_[cnt++] = v;
        }
    }

    /* subtree sizes and heavy child, backwards order. */
    for (int i = cnt - 1; i >= 0; --i) {
        int u = order_[i];
        sz[u] = 1;
        int best = 0;
        heavy[u] = 0;
        for (size_t k = 0; k < adj[u].size(); ++k) {
            int v = adj[u][k];
            if (par[v] != u) continue;
            sz[u] += sz[v];
            if (sz[v] > best) {
                best = sz[v];
                heavy[u] = v;
            }
        }
    }

    /* decompose: every non-heavy child (and the root) starts a chain. */
    timer = 0;
    for (int i = 0; i < cnt; ++i) {
        int v = order_[i];
        if (v != 1 && heavy[par[v]] == v) continue;
        for (int x = v; x != 0; x = heavy[x]) {
            top[x] = v;
            dfn[x] = ++timer;
            rnk[timer] = x;
        }
    }

    segInit(n);
    for (int i = 1; i <= n; ++i) segSet(dfn[i], w[i]);

    long long q;
    if (!readInt(q)) return 0;
    char cmd[16];
    for (long long t = 0; t < q; ++t) {
        readWord(cmd);
        long long a, b;
        readInt(a);
        readInt(b);
        if (cmd[0] == 'C') {
            segSet(dfn[(int)a], b);
        } else {
            int u = (int)a, v = (int)b;
            long long ansMax = NEG;
            long long ansSum = 0;
            while (top[u] != top[v]) {
                if (dep[top[u]] < dep[top[v]]) {
                    int tmp = u; u = v; v = tmp;
                }
                long long m, s;
                segQuery(dfn[top[u]], dfn[u], m, s);
                if (m > ansMax) ansMax = m;
                ansSum += s;
                u = par[top[u]];
            }
            if (dep[u] > dep[v]) {
                int tmp = u; u = v; v = tmp;
            }
            long long m, s;
            segQuery(dfn[u], dfn[v], m, s);
            if (m > ansMax) ansMax = m;
            ansSum += s;
            if (cmd[1] == 'M') printf("%lld\n", ansMax);
            else printf("%lld\n", ansSum);
        }
    }
    return 0;
}
