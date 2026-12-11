/* BZOJ 3531 / Hydro bzoj-P3531   [Sdoi2014] Travel
 *
 * Task: a tree on N cities.  City i has a rating W[i] and a religion C[i].
 * Four events:
 *   CC x c  : city x converts to religion c
 *   CW x w  : city x changes its rating to w
 *   QS x y  : sum of ratings of the cities on the simple path x..y that have
 *             the same religion as x (the statement guarantees C[x] == C[y])
 *   QM x y  : the maximum of those ratings
 *
 * ---------------------------------------------------------------------------
 * Step 1: heavy-light decomposition.
 *
 * Every path splits into O(log N) contiguous ranges of one heavy chain, and
 * chain ranges are contiguous in the dfs order, so a path query becomes
 * O(log N) range queries on an array indexed by dfs order.  The decomposition
 * is built with an explicit stack / BFS order (an N = 1e5 chain of 1e5 nodes
 * would overflow a recursive dfs).
 *
 * Step 2: one segment tree per religion.
 *
 * The two node updates (CC / CW) are point updates and the two queries are
 * range queries, so a segment tree keyed by dfs order answers each piece.
 * Because "same religion as x" has to be filtered inside the range, a single
 * global tree is not enough.  Keep a segment tree for every religion that
 * stores, at dfs position p, W[p] if C[p] equals that religion and neutral
 * values otherwise (0 for a sum, -INF for a maximum).  Then a range query on
 * religion g's tree counts exactly the cities of religion g in that range.
 *
 * Step 3: the trees are built offline over compressed coordinates.
 *
 * Allocating a full dynamic segment tree per religion costs O((N+Q) log N)
 * nodes, roughly 3.6e6, which is heavy for this limit.  Instead the whole
 * input is read first and, for every religion, the set of dfs positions that
 * can ever belong to it is collected:
 *   - the initial position of every city,
 *   - the position of x for every CC x c event (religion c <<gets>> a slot).
 * A city never loses a slot: when it leaves a religion, its leaf is merely set
 * back to the neutral values, so the position still exists in that tree.
 * Each religion then gets a compact iterative segment tree over its own sorted
 * positions; a dfs range [l, r] maps to the index range
 * [lower_bound(l), upper_bound(r) - 1] inside that list.  Total memory is
 * O(N + Q) instead of O((N+Q) log N), and every operation stays polylog.
 *
 * Complexity: build O(N + Q), each event O(log^2 N) for QS/QM (O(log N) chain
 * ranges times an O(log N) segment tree walk) and O(log N) for CC/CW.
 * Memory O(N + Q).
 *
 * The input is plain text: no BZOJ "Uncompress" header appears in this data.
 */
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static const int MAXR = 100005;
static const int NEG = -1000000000;

int n, qn;
int wt[MAXN], rel[MAXN];

/* ---- HLD arrays ---- */
int par_[MAXN], dep_[MAXN], sz_[MAXN], heavy_[MAXN], top_[MAXN], dfn_[MAXN];

/* ---- events ---- */
int opT[MAXN];   /* 0 = CC, 1 = CW, 2 = QS, 3 = QM */
int opA[MAXN], opB[MAXN];

/* ---- per religion compressed positions and segment trees ---- */
vector<int> rpos[MAXR];
vector<int> ssum[MAXR];
vector<int> smax_[MAXR];

static void point_set(int g, int idx, int vsum, int vmax) {
    int s = (int)rpos[g].size();
    vector<int> &S = ssum[g];
    vector<int> &M = smax_[g];
    int p = idx + s;
    S[p] = vsum;
    M[p] = vmax;
    for (p >>= 1; p; p >>= 1) {
        S[p] = S[p << 1] + S[p << 1 | 1];
        int a = M[p << 1], b = M[p << 1 | 1];
        M[p] = a > b ? a : b;
    }
}

static long long range_sum(int g, int l, int r) {
    if (l > r) return 0;
    const vector<int> &S = ssum[g];
    int s = (int)rpos[g].size();
    long long res = 0;
    int L = l + s, R = r + s + 1;
    while (L < R) {
        if (L & 1) res += S[L++];
        if (R & 1) res += S[--R];
        L >>= 1;
        R >>= 1;
    }
    return res;
}

static int range_max(int g, int l, int r) {
    if (l > r) return NEG;
    const vector<int> &M = smax_[g];
    int s = (int)rpos[g].size();
    int res = NEG;
    int L = l + s, R = r + s + 1;
    while (L < R) {
        if (L & 1) {
            if (M[L] > res) res = M[L];
            ++L;
        }
        if (R & 1) {
            --R;
            if (M[R] > res) res = M[R];
        }
        L >>= 1;
        R >>= 1;
    }
    return res;
}

int main() {
    if (scanf("%d %d", &n, &qn) != 2) return 0;
    int maxr = 1;
    for (int i = 1; i <= n; ++i) {
        scanf("%d %d", &wt[i], &rel[i]);
        if (rel[i] > maxr) maxr = rel[i];
    }

    /* adjacency as forward lists */
    static int efrom[2 * MAXN], eto[2 * MAXN], ehead[MAXN], enext[2 * MAXN];
    int ecnt = 0;
    memset(ehead, -1, sizeof(ehead));
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d %d", &x, &y);
        efrom[ecnt] = x; eto[ecnt] = y; enext[ecnt] = ehead[x]; ehead[x] = ecnt; ++ecnt;
        efrom[ecnt] = y; eto[ecnt] = x; enext[ecnt] = ehead[y]; ehead[y] = ecnt; ++ecnt;
    }

    /* read every event first: needed for the offline coordinate collection */
    char buf[8];
    for (int i = 0; i < qn; ++i) {
        scanf("%s", buf);
        int a, b;
        scanf("%d %d", &a, &b);
        opA[i] = a;
        opB[i] = b;
        if (buf[0] == 'C' && buf[1] == 'C') opT[i] = 0;
        else if (buf[0] == 'C' && buf[1] == 'W') opT[i] = 1;
        else if (buf[0] == 'Q' && buf[1] == 'S') opT[i] = 2;
        else opT[i] = 3;
        if (opT[i] == 1 || opT[i] == 0) {
            if (opT[i] == 0 && b > maxr) maxr = b;
        }
    }
    if (maxr > MAXR - 1) maxr = MAXR - 1;

    /* ---- iterative heavy-light decomposition ---- */
    static int order[MAXN];
    int on = 0;
    order[on++] = 1;
    par_[1] = 0;
    dep_[1] = 0;
    for (int i = 0; i < on; ++i) {
        int u = order[i];
        for (int e = ehead[u]; e != -1; e = enext[e]) {
            int v = eto[e];
            if (v == par_[u]) continue;
            par_[v] = u;
            dep_[v] = dep_[u] + 1;
            order[on++] = v;
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        sz_[u] = 1;
        int best = 0, bv = 0;
        for (int e = ehead[u]; e != -1; e = enext[e]) {
            int v = eto[e];
            if (v == par_[u]) continue;
            sz_[u] += sz_[v];
            if (sz_[v] > best) { best = sz_[v]; bv = v; }
        }
        heavy_[u] = bv;
    }
    static int stk[MAXN];
    int sn = 0;
    stk[sn++] = 1;
    int timer = 0;
    while (sn) {
        int u = stk[--sn];
        for (int t = u; t; t = heavy_[t]) {
            top_[t] = u;
            dfn_[t] = timer++;
            for (int e = ehead[t]; e != -1; e = enext[e]) {
                int v = eto[e];
                if (v != par_[t] && v != heavy_[t]) stk[sn++] = v;
            }
        }
    }

    /* ---- collect every (religion, dfs position) pair that may occur ---- */
    for (int i = 1; i <= n; ++i) rpos[rel[i]].push_back(dfn_[i]);
    for (int i = 0; i < qn; ++i)
        if (opT[i] == 0) rpos[opB[i]].push_back(dfn_[opA[i]]);

    for (int g = 1; g <= maxr; ++g) {
        if (rpos[g].empty()) continue;
        vector<int> &P = rpos[g];
        sort(P.begin(), P.end());
        P.erase(unique(P.begin(), P.end()), P.end());
        int s = (int)P.size();
        ssum[g].assign(2 * s, 0);
        smax_[g].assign(2 * s, NEG);
    }

    /* ---- place the initial ratings ---- */
    for (int i = 1; i <= n; ++i) {
        int g = rel[i];
        int idx = (int)(lower_bound(rpos[g].begin(), rpos[g].end(), dfn_[i]) - rpos[g].begin());
        point_set(g, idx, wt[i], wt[i]);
    }

    for (int i = 0; i < qn; ++i) {
        int t = opT[i];
        if (t == 0) {                       /* CC x c */
            int x = opA[i], nc = opB[i];
            int oc = rel[x];
            if (oc == nc) continue;
            int i1 = (int)(lower_bound(rpos[oc].begin(), rpos[oc].end(), dfn_[x]) - rpos[oc].begin());
            point_set(oc, i1, 0, NEG);
            rel[x] = nc;
            int i2 = (int)(lower_bound(rpos[nc].begin(), rpos[nc].end(), dfn_[x]) - rpos[nc].begin());
            point_set(nc, i2, wt[x], wt[x]);
        } else if (t == 1) {                /* CW x w */
            int x = opA[i], nw = opB[i];
            wt[x] = nw;
            int g = rel[x];
            int idx = (int)(lower_bound(rpos[g].begin(), rpos[g].end(), dfn_[x]) - rpos[g].begin());
            point_set(g, idx, nw, nw);
        } else {
            int x = opA[i], y = opB[i];
            int g = rel[x];
            const vector<int> &P = rpos[g];
            long long ans = 0;
            int amax = NEG;
            int a = x, b = y;
            while (top_[a] != top_[b]) {
                if (dep_[top_[a]] < dep_[top_[b]]) { int tmp = a; a = b; b = tmp; }
                int l = dfn_[top_[a]], r = dfn_[a];
                int L = (int)(lower_bound(P.begin(), P.end(), l) - P.begin());
                int R = (int)(upper_bound(P.begin(), P.end(), r) - P.begin()) - 1;
                if (L <= R) {
                    if (t == 2) ans += range_sum(g, L, R);
                    else { int m = range_max(g, L, R); if (m > amax) amax = m; }
                }
                a = par_[top_[a]];
            }
            {
                int l = dfn_[a], r = dfn_[b];
                if (l > r) { int tmp = l; l = r; r = tmp; }
                int L = (int)(lower_bound(P.begin(), P.end(), l) - P.begin());
                int R = (int)(upper_bound(P.begin(), P.end(), r) - P.begin()) - 1;
                if (L <= R) {
                    if (t == 2) ans += range_sum(g, L, R);
                    else { int m = range_max(g, L, R); if (m > amax) amax = m; }
                }
            }
            if (t == 2) printf("%lld\n", ans);
            else printf("%d\n", amax);
        }
    }
    return 0;
}
