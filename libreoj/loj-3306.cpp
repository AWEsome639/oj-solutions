/*
 * LOJ 3306 - "Message Passing" (Joint Provincial Selection 2020, B)
 *
 * Task: a tree with n nodes.  Each query (x, k) asks: if node x receives a
 * message on day 0, how many nodes receive it for the first time on day k?
 * Equivalently: how many nodes are at distance exactly k from x?
 *
 * Constraints: T test cases, 1 <= T <= 5, 1 <= n, m <= 10^5,
 *              1 <= x <= n, 0 <= k < n.  Time 2 s, memory 256 MiB.
 *
 * Algorithm: centroid decomposition with per-centroid distance histograms.
 *
 * Build:
 *   - Repeatedly take the centroid c of the current component, remove it,
 *     and recurse on every remaining component.
 *   - all[c][t] = number of nodes in the component of c at distance t from c
 *     (counting c itself at t = 0).
 *   - For every child branch B of c: sub[B][t] = number of nodes of B at
 *     distance t from c.  (B is identified by the neighbour of c.)
 *   - For every node u and every centroid ancestor c of u we store the triple
 *     (c, dist(u, c), branch of c that contains u; branch = -1 if u == c).
 *
 * Query (x, k):
 *   answer = sum over all stored triples (c, d, B) of x:
 *                all[c][k - d]  -  (B >= 0 ? sub[B][k - d] : 0)
 *            where terms with k - d < 0 or k - d out of range are skipped
 *            (the histogram simply does not contain that distance).
 *
 * Correctness proof:
 *   Fix y with dist(x, y) = k and let c be the LCA of x and y in the centroid
 *   tree.  When c was removed, x and y fell into different components of
 *   T - c (or one of them was c), hence the unique x-y path passes through c
 *   and dist(x, c) + dist(c, y) = k.
 *   - Levels strictly below c on the x-side: the component of such a centroid
 *     c' does not contain y (y was separated at c), so y is not in all[c'].
 *   - Level c: y is in c's component.  If y != c it lies in a branch different
 *     from x's branch, so all[c][k-d] counts it and sub[B][k-d] does not.
 *     If y == c, d = k and it is counted by all[c][0] once.
 *   - Levels strictly above c: x and y are in the same branch of that
 *     centroid c', so y is subtracted by sub[B'][k-d'] whenever it was added
 *     by all[c'][k-d'].
 *   Hence every y at distance k is counted exactly once, and no other node is
 *   counted, so the formula is exact.
 *
 * Complexity:
 *   Build O(n log n) time and memory (each node appears in O(log n) levels,
 *   centroids guarantee components at least halve).  Each query is O(log n)
 *   lookups.  Overall O((n + m) log n) per test case.
 *
 * Note: the per-level histograms are plain counts; no modular arithmetic and
 * no division is used anywhere.
 */

#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

namespace fastio {
static const int BUFSZ = 1 << 16;
static char buf[BUFSZ];
static int blen = 0, bpos = 0;
static inline int gc() {
    if (bpos == blen) {
        blen = (int)fread(buf, 1, BUFSZ, stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return (unsigned char)buf[bpos++];
}
static inline int readInt() {
    int c = gc();
    while (c >= 0 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c < 0) return 0;              /* truncated input: stop instead of spinning */
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}
} // namespace fastio

const int MAXN = 100005;

int n, m;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
bool removed[MAXN];
int sz[MAXN], par[MAXN], distv[MAXN];
int order[MAXN], ordN;
int stk[MAXN];

struct Entry { int c, d, b; };
vector<Entry> anc[MAXN];
vector<int> allc[MAXN];
vector<vector<int> > branches;

static inline void addEdge(int u, int v) {
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

/* Find the centroid of the component containing start (removed nodes are
 * treated as absent).  Iterative, so a path of length 10^5 is safe. */
int getCentroid(int start) {
    ordN = 0;
    order[ordN++] = start;
    par[start] = 0;
    for (int i = 0; i < ordN; ++i) {
        int u = order[i];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v != par[u] && !removed[v]) {
                par[v] = u;
                order[ordN++] = v;
            }
        }
    }
    for (int i = 0; i < ordN; ++i) sz[order[i]] = 1;
    for (int i = ordN - 1; i > 0; --i) {
        int u = order[i];
        sz[par[u]] += sz[u];
    }
    int total = ordN;
    int best = start, bestmx = total + 1;
    for (int i = 0; i < ordN; ++i) {
        int u = order[i];
        int mx = total - sz[u];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (!removed[v] && par[v] == u) {
                if (sz[v] > mx) mx = sz[v];
            }
        }
        if (mx < bestmx) { bestmx = mx; best = u; }
    }
    return best;
}

void decompose(int start) {
    int c = getCentroid(start);
    removed[c] = true;

    /* Entry of the centroid itself: distance 0, no branch. */
    allc[c].clear();
    allc[c].push_back(1);
    anc[c].push_back(Entry{c, 0, -1});

    /* Split the component of c into the branches hanging from c. */
    for (int e = head[c]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (removed[v]) continue;
        int bid = (int)branches.size();
        vector<int> cnt;              /* cnt[t] = nodes at distance t from c */
        int hd = 0, tl = 0;
        stk[tl++] = v;
        par[v] = c;
        distv[v] = 1;
        while (hd < tl) {
            int u = stk[hd++];
            int du = distv[u];
            if ((int)cnt.size() < du + 1) cnt.resize(du + 1, 0);
            ++cnt[du];
            anc[u].push_back(Entry{c, du, bid});
            for (int f = head[u]; f != -1; f = nxt[f]) {
                int w = to[f];
                if (!removed[w] && w != par[u]) {
                    par[w] = u;
                    distv[w] = du + 1;
                    stk[tl++] = w;
                }
            }
        }
        branches.push_back(vector<int>());
        branches.back().swap(cnt);
        const vector<int>& bv = branches[bid];
        if ((int)allc[c].size() < (int)bv.size())
            allc[c].resize(bv.size(), 0);
        for (int d = 1; d < (int)bv.size(); ++d) allc[c][d] += bv[d];
    }

    /* Recurse on the remaining components (each starts at a neighbour of c). */
    for (int e = head[c]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (!removed[v]) decompose(v);
    }
}

void solveOne() {
    n = fastio::readInt();
    m = fastio::readInt();
    ecnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        removed[i] = false;
        anc[i].clear();
        allc[i].clear();
    }
    branches.clear();
    for (int i = 1; i < n; ++i) {
        int a = fastio::readInt();
        int b = fastio::readInt();
        addEdge(a, b);
        addEdge(b, a);
    }

    decompose(1);

    for (int i = 0; i < m; ++i) {
        int x = fastio::readInt();
        int k = fastio::readInt();
        int ans = 0;
        const vector<Entry>& vec = anc[x];
        for (size_t j = 0; j < vec.size(); ++j) {
            const Entry& en = vec[j];
            int t = k - en.d;
            if (t < 0) continue;
            if (t < (int)allc[en.c].size()) ans += allc[en.c][t];
            if (en.b >= 0 && t < (int)branches[en.b].size())
                ans -= branches[en.b][t];
        }
        printf("%d\n", ans);
    }
}

int main() {
    int T = fastio::readInt();
    while (T-- > 0) solveOne();
    return 0;
}
