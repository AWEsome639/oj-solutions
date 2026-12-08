/*
 * LOJ 5543 "CSP-S 2025" road repair   (API id 45154)
 *
 * MODEL
 *   Pick a subset S of towns; pay sum_{j in S} c[j].  The result must connect
 *   all n original cities; a town that is paid for may get any number of
 *   roads to cities, each at cost a[j][i].  Since all costs are >= 0 an
 *   optimal structure is a tree, i.e. a spanning tree of (cities U S) where
 *   the edge set is (m original roads) U (star edges of towns in S).
 *   answer = min over S of  sum_{j in S} c[j] + MST(cities U S).
 *   (Forcing S to be spanned is harmless: a useless town is a leaf, dropping
 *   it never increases the cost, so the minimum is still right.)
 *
 * KEY LEMMA 1 (only MST edges of the road graph matter)
 *   Let T0 be an MST of the original road graph.  For every S there is an MST
 *   of the augmented graph using only original edges that lie in T0.
 *   Proof: let T be an MST of the augmented graph and let e in T be an
 *   original edge with e not in T0.  Removing e splits T into A and B.  In
 *   T0 + e the path joining e's endpoints starts in A and ends in B, so some
 *   edge f of that path crosses the cut; f is not in T.  The cycle property
 *   of T0 (e not in T0) gives w(f) <= w(e).  Hence T - e + f is spanning,
 *   costs no more, and has one fewer "original edge outside T0".  Iterate.
 *
 * KEY LEMMA 2 (incremental MST)
 *   For any edge set F, MST(A U F) is an MST of (MST(A) U F).  Therefore we
 *   may start from T0 and add one town at a time, keeping only the current
 *   MST.  Kruskal on the union of two sorted lists gives the next MST.
 *
 * ALGORITHM
 *   1. read m roads, sort by cost, Kruskal -> T0 (n-1 edges) and base cost.
 *   2. read c[j] and a[j][*]; sort every star list by cost.
 *   3. DFS over subsets in increasing town index: at a node with town set S
 *      (sorted MST list, |S| = depth) try every j > last, merge the sorted
 *      lists, run Kruskal on n+depth+1 nodes, recurse.
 *      Every subset is reached exactly once.
 *   Complexity O(m log m + 2^k * n * alpha(n)), k <= 10, n <= 1e4.
 *
 * INPUT / OUTPUT: files road.in / road.out (judgeInfo.fileIo is non-empty).
 * All arithmetic in long long: up to (n-1)*1e9 + 10*1e9 ~ 1e13.
 */
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long ll;

static char ibuf[1 << 20];
static size_t ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline int rd() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

struct Edge { int w, u, v; };
static inline bool byW(const Edge &a, const Edge &b) { return a.w < b.w; }

static const int MAXN = 10016;
struct DSU {
    int p[MAXN], r[MAXN];
    void init(int n) { for (int i = 0; i < n; i++) { p[i] = i; r[i] = 0; } }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool uni(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (r[a] < r[b]) { int t = a; a = b; b = t; }
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
        return true;
    }
};

static int n, m, k;
static ll cval[12];
static vector<Edge> starE[12];
static ll ans;

static void dfs(int last, int depth, const vector<Edge> &mst, ll mw, ll csum) {
    ll cand = csum + mw;
    if (cand < ans) ans = cand;
    if (csum >= ans) return;               /* edge costs are >= 0: no child beats it */
    for (int j = last + 1; j < k; j++) {
        if (csum + cval[j] >= ans) continue;   /* prune: pay at least c[j] */
        const vector<Edge> &sj = starE[j];
        vector<Edge> merged;
        merged.reserve(mst.size() + sj.size());
        size_t a = 0, b = 0;
        while (a < mst.size() && b < sj.size()) {
            if (mst[a].w <= sj[b].w) merged.push_back(mst[a++]);
            else merged.push_back(sj[b++]);
        }
        while (a < mst.size()) merged.push_back(mst[a++]);
        while (b < sj.size()) merged.push_back(sj[b++]);

        int nodes = n + depth + 1;
        DSU d; d.init(n + k);
        vector<Edge> nm;
        nm.reserve(nodes);
        ll nw = 0;
        for (size_t e = 0; e < merged.size(); e++) {
            if (d.uni(merged[e].u, merged[e].v)) {
                nm.push_back(merged[e]);
                nw += merged[e].w;
                if ((int)nm.size() == nodes - 1) break;
            }
        }
        dfs(j, depth + 1, nm, nw, csum + cval[j]);
    }
}

int main() {
    if (!freopen("road.in", "r", stdin)) return 0;
    if (!freopen("road.out", "w", stdout)) return 0;

    n = rd(); m = rd(); k = rd();
    vector<Edge> es;
    es.resize(m);
    for (int i = 0; i < m; i++) { es[i].u = rd() - 1; es[i].v = rd() - 1; es[i].w = rd(); }
    sort(es.begin(), es.end(), byW);

    vector<Edge> t0;
    t0.reserve(n);
    ll base = 0;
    {
        DSU d; d.init(n);
        for (int i = 0; i < m && (int)t0.size() < n - 1; i++)
            if (d.uni(es[i].u, es[i].v)) { t0.push_back(es[i]); base += es[i].w; }
    }
    for (int j = 0; j < k; j++) {
        cval[j] = rd();
        starE[j].resize(n);
        for (int i = 0; i < n; i++) { starE[j][i].u = n + j; starE[j][i].v = i; starE[j][i].w = rd(); }
        sort(starE[j].begin(), starE[j].end(), byW);
    }

    ans = base;
    if (k > 0) {
        vector<Edge> rootMst = t0;
        dfs(-1, 0, rootMst, base, 0);
    }
    printf("%lld\n", ans);
    return 0;
}
