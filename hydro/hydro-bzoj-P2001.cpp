// BZOJ P2001 [HNOI2010] City Construction
// Offline dynamic MST: divide and conquer on the query timeline with
// contraction (forced static edges) + reduction (drop useless static edges),
// using a rollback DSU with union by size (NO path compression).
//
// Per node [l,r]:
//   dyn = edges whose weight is changed by some query in [l,r]
//   1) contraction: run Kruskal with every dyn edge weighted -INF (they are
//      processed first).  Every *static* edge chosen there is forced into the
//      MST for all times in [l,r]: add it to base and contract its endpoints.
//      (Free dyn edges are NOT contracted: their real weight is unknown.)
//   2) reduction: run Kruskal on the contracted graph with dyn edges weighted
//      +INF (processed last).  Static edges that are not chosen can never be
//      in an MST inside [l,r], so drop them.
//   After contraction the node count is at most (#components + |dyn|) and
//   |dyn| <= r-l+1, hence a node holds O(r-l+1) edges and the total work is
//   O((n+m+q) log q * alpha) plus O(q log q log q) for re-sorting.
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long ll;

static const int MAXN = 20005;
static const int MAXM = 50005;

struct Edge {
    int u, v, id;
    int w;
};

static inline bool cmpEdge(const Edge &a, const Edge &b) {
    if (a.w != b.w) return a.w < b.w;
    return a.id < b.id;
}

static int n, m, qn;
static int qk[MAXM];        // query: edge index
static int qd[MAXM];        // query: new weight
static ll ansArr[MAXM];

// rollback DSU: union by size only, no path compression
static int par[MAXN], siz[MAXN];
static int histArr[2 * MAXM + MAXN + 16];
static int hsz;

static inline int dsuFind(int x) {
    while (par[x] != x) x = par[x];
    return x;
}
static inline bool dsuUnite(int a, int b) {
    a = dsuFind(a);
    b = dsuFind(b);
    if (a == b) return false;
    if (siz[a] < siz[b]) { int t = a; a = b; b = t; }
    par[b] = a;
    siz[a] += siz[b];
    histArr[hsz++] = b;
    return true;
}
static inline void dsuRollback(int snap) {
    while (hsz > snap) {
        int b = histArr[--hsz];
        int a = par[b];
        siz[a] -= siz[b];
        par[b] = b;
    }
}

static char dyn[MAXM];
static int curPos[MAXM];

static void solve(int l, int r, vector<Edge> &E, ll base) {
    if (l == r) {
        // apply query l: the target edge takes weight qd[l].  It may have been
        // dropped earlier as provably useless, in which case it cannot matter.
        int target = qk[l];
        size_t sz = E.size();
        for (size_t i = 0; i < sz; i++)
            if (E[i].id == target) { E[i].w = qd[l]; break; }
        // E is tiny here: insertion sort by (w, id)
        for (size_t i = 1; i < sz; i++) {
            Edge t = E[i];
            size_t j = i;
            while (j > 0 && (E[j - 1].w > t.w || (E[j - 1].w == t.w && E[j - 1].id > t.id))) {
                E[j] = E[j - 1];
                j--;
            }
            E[j] = t;
        }
        int snap = hsz;
        ll tot = base;
        for (size_t i = 0; i < sz; i++)
            if (dsuUnite(E[i].u, E[i].v)) tot += (ll)E[i].w;
        ansArr[l] = tot;
        dsuRollback(snap);
        return;
    }
    int mid = (l + r) >> 1;
    for (int j = l; j <= r; j++) dyn[qk[j]] = 1;

    size_t esz = E.size();
    int snap0 = hsz;
    // ---- contraction: free (dyn) edges first
    for (size_t i = 0; i < esz; i++)
        if (dyn[E[i].id]) dsuUnite(E[i].u, E[i].v);
    // statics in (w,id) order; the chosen ones are forced
    vector<Edge> forced;
    forced.reserve(64);
    for (size_t i = 0; i < esz; i++) {
        if (dyn[E[i].id]) continue;
        if (dsuUnite(E[i].u, E[i].v)) {
            forced.push_back(E[i]);
            base += (ll)E[i].w;
        }
    }
    dsuRollback(snap0);
    for (size_t i = 0; i < forced.size(); i++)
        dsuUnite(forced[i].u, forced[i].v);
    vector<Edge>().swap(forced);

    // ---- reduction: statics first (dyn edges behave as +INF)
    vector<char> keep(esz, 0);
    int snap1 = hsz;
    for (size_t i = 0; i < esz; i++) {
        if (dyn[E[i].id]) continue;
        if (dsuUnite(E[i].u, E[i].v)) keep[i] = 1;
    }
    dsuRollback(snap1);

    vector<Edge> ne;
    ne.reserve(esz);
    for (size_t i = 0; i < esz; i++) {
        if (dyn[E[i].id]) {
            // a dyn edge inside one contracted component closes a cycle of
            // forced edges, so it is never used at any time in [l,r]
            if (dsuFind(E[i].u) != dsuFind(E[i].v)) ne.push_back(E[i]);
            else curPos[E[i].id] = -1;
        } else if (keep[i]) {
            ne.push_back(E[i]);
        } else {
            curPos[E[i].id] = -1;
        }
    }
    for (int j = l; j <= r; j++) dyn[qk[j]] = 0;
    for (size_t i = 0; i < ne.size(); i++) curPos[ne[i].id] = (int)i;

    vector<Edge> le = ne;               // left child: weights as of time l
    for (int j = l; j <= mid; j++) {    // right child: applied up to query mid
        int p = curPos[qk[j]];
        if (p >= 0) ne[p].w = qd[j];
    }
    sort(ne.begin(), ne.end(), cmpEdge);
    solve(l, mid, le, base);
    solve(mid + 1, r, ne, base);
    dsuRollback(snap0);                 // undo this node's contractions
}

int main() {
    if (scanf("%d %d %d", &n, &m, &qn) != 3) return 0;
    vector<Edge> root;
    root.reserve(m);
    for (int i = 1; i <= m; i++) {
        Edge e;
        if (scanf("%d %d %d", &e.u, &e.v, &e.w) != 3) return 0;
        e.id = i;
        root.push_back(e);
    }
    for (int j = 1; j <= qn; j++) {
        if (scanf("%d %d", &qk[j], &qd[j]) != 2) return 0;
    }
    for (int i = 1; i <= n; i++) { par[i] = i; siz[i] = 1; }
    for (int i = 0; i <= m; i++) curPos[i] = -1;
    sort(root.begin(), root.end(), cmpEdge);
    if (qn > 0) solve(1, qn, root, 0);
    for (int j = 1; j <= qn; j++) printf("%lld\n", ansArr[j]);
    return 0;
}
