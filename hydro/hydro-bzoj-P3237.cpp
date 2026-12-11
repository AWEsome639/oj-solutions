/*
 * bzoj#P3237  [AHOI2013] Lian Tong Tu  (Connected Graph)
 *
 * Task: an undirected, connected, simple graph with n vertices and m edges
 * (edge i is the i-th input edge).  There are k independent queries; query i
 * is a set S_i of edge ids.  For each query print "Connected" if the graph is
 * still connected after deleting every edge of S_i, otherwise "Disconnected".
 *
 * Derivation
 * ----------
 * A single query asks "is G - S_i connected", i.e. a dynamic connectivity
 * question in which every edge has a lifetime over the queries:
 *   edge e is ALIVE on query i  <=>  i is not one of the queries deleting e.
 * Because the complete input is available before we answer anything, the
 * lifetimes can be processed offline by divide and conquer over the query
 * axis ("segment tree over time", the CDQ idea in its interval form):
 *
 *   1. Build a segment tree whose leaves are the queries 1..k.
 *   2. Let L_e be the sorted list of queries that delete edge e.  The alive
 *      set of e is the complement of L_e inside [1,k], a union of at most
 *      |L_e|+1 intervals:
 *          [1, L_e[0]-1], [L_e[t]+1, L_e[t+1]-1], ..., [L_e[last]+1, k].
 *      Each interval is cut into O(log k) canonical segment tree nodes and
 *      edge e is stored on those nodes.
 *   3. DFS the tree.  On entering a node union all edges stored there into a
 *      DSU with rollback; on leaving the node undo exactly those unions.  At
 *      a leaf the DSU holds exactly the edges alive for that query, hence the
 *      answer is "number of DSU components == 1".
 *
 *   4. An edge that no query deletes is alive everywhere.  Instead of pushing
 *      it through the tree we union it once before the DFS and never roll it
 *      back; that alone removes the O(m log k) factor for the bulk of the
 *      edges (BZOJ data has m = 2e5 but only sum c_i edge mentions).
 *
 * Complexity
 *   intervals      = sum over e of (|L_e|+1 for edges with L_e != empty)
 *                  <= (sum c_i) + min(m, sum c_i)
 *   stored refs    = O(intervals * log k)
 *   each ref costs one union attempt  = 2 finds = O(log n)  (rollback DSU
 *   cannot use path compression, but union by size bounds the depth by
 *   log2 n <= 17)
 *   total          = O( (m + sum c_i) log k log n + (n+m) alpha(n) )
 *   memory         = O(intervals * log k) ints + O(n + m + k)
 *
 * Correctness rests on: (a) the complement decomposition is exact, (b) a
 * canonical interval decomposition hangs an edge exactly on the nodes whose
 * leaves are inside the interval, so a leaf's root path collects exactly the
 * alive edges, twice-safe because duplicates only cause a no-op union.
 *
 * Everything below is written for C++14 and plain ASCII.
 */
#include <cstdio>
#include <vector>

using namespace std;

static const int MAXN = 100005;
static const int MAXM = 200005;

static int n, m, k;

static int eu[MAXM], ev[MAXM];   /* edge endpoints, 1-based edge ids       */
static int par[MAXN], dsuSz[MAXN];
static int comps;                /* current number of DSU components       */

/* One rollback record: par[a] was b (and before the union sz[b] was szb).  */
struct Chg {
    int a, b, szb;
};
static vector<Chg> hist;

/* iterative find: rollback DSU must not compress paths                    */
static inline int findRoot(int x) {
    while (par[x] != x) x = par[x];
    return x;
}

/* union by size; pushes at most one record, a no-op pushes nothing         */
static inline void unite(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return;
    if (dsuSz[a] > dsuSz[b]) { int t = a; a = b; b = t; }
    Chg c;
    c.a = a; c.b = b; c.szb = dsuSz[b];
    hist.push_back(c);
    par[a] = b;
    dsuSz[b] += dsuSz[a];
    --comps;
}

/* undo every union recorded after position snap                             */
static inline void rollback(size_t snap) {
    while (hist.size() > snap) {
        Chg c = hist.back();
        hist.pop_back();
        par[c.a] = c.a;
        dsuSz[c.b] = c.szb;
        ++comps;
    }
}

/* segment tree over the queries                                            */
static vector<vector<int> > seg;
static int segN;                        /* highest usable node index        */

static void addInterval(int node, int l, int r, int ql, int qr, int e) {
    if (ql <= l && r <= qr) {
        seg[node].push_back(e);
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) addInterval(node << 1, l, mid, ql, qr, e);
    if (qr > mid) addInterval(node << 1 | 1, mid + 1, r, ql, qr, e);
}

static vector<unsigned char> answer;    /* 1 = Connected, 0 = Disconnected  */

static void dfs(int node, int l, int r) {
    size_t snap = hist.size();
    const vector<int> &bag = seg[node];
    for (size_t i = 0; i < bag.size(); ++i) unite(eu[bag[i]], ev[bag[i]]);
    if (l == r) {
        answer[l] = (comps == 1) ? 1 : 0;
    } else {
        int mid = (l + r) >> 1;
        dfs(node << 1, l, mid);
        dfs(node << 1 | 1, mid + 1, r);
    }
    rollback(snap);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= m; ++i) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
    }
    if (scanf("%d", &k) != 1) k = 0;

    /* L_e : queries deleting edge e, in increasing order (input order).     */
    /* stamp[] both deduplicates a query list and makes the list sorted.    */
    vector<vector<int> > delL(m + 1);
    vector<int> stamp(m + 1, 0);
    for (int i = 1; i <= k; ++i) {
        int c;
        if (scanf("%d", &c) != 1) return 0;
        for (int j = 0; j < c; ++j) {
            int e;
            if (scanf("%d", &e) != 1) return 0;
            if (e < 1 || e > m) continue;        /* defensive, never in spec */
            if (stamp[e] == i) continue;         /* a set: drop duplicates   */
            stamp[e] = i;
            delL[e].push_back(i);
        }
    }

    for (int i = 1; i <= n; ++i) { par[i] = i; dsuSz[i] = 1; }
    comps = n;

    /* Edges alive on every query: one permanent union, never rolled back.   */
    for (int e = 1; e <= m; ++e) {
        if (delL[e].empty()) unite(eu[e], ev[e]);
    }
    hist.clear();                 /* the permanent unions are final         */

    if (k > 0) {
        seg.assign((size_t)4 * k + 8, vector<int>());
        for (int e = 1; e <= m; ++e) {
            const vector<int> &L = delL[e];
            if (L.empty()) continue;
            if (L[0] > 1) addInterval(1, 1, k, 1, L[0] - 1, e);
            for (size_t t = 0; t + 1 < L.size(); ++t) {
                if (L[t] + 1 <= L[t + 1] - 1)
                    addInterval(1, 1, k, L[t] + 1, L[t + 1] - 1, e);
            }
            if (L.back() < k) addInterval(1, 1, k, L.back() + 1, k, e);
        }
        answer.assign(k + 1, 0);
        dfs(1, 1, k);
        for (int i = 1; i <= k; ++i)
            puts(answer[i] ? "Connected" : "Disconnected");
    }
    return 0;
}
