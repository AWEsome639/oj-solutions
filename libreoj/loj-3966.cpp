// LibreOJ #3966 (displayId 3966, apiId 42725) "JOISC 2023 Day1" Two Currencies
// AC rate 124/272 = 45.6%, checker = lines, fileIo = none, 4 official samples.
// ---------------------------------------------------------------------------
// [Statement]
// Tree with n nodes and n-1 roads (road i connects A_i and B_i). m toll gates,
// gate j sits on road P_j and costs either 1 gold coin or C_j silver coins.
// q queries (S,T,X,Y): a citizen with X gold and Y silver goes from S to T
// along the unique path; he must pass every gate on that path and pay it with
// either 1 gold or C_j silver. Maximize the gold coins left; -1 if impossible.
// Limits: n,m,q <= 1e5, C_j <= 1e9, X <= 1e9, Y <= 1e18.
//
// [Reduction]
// Let M(S,T) be the multiset of C values of all gates on the S-T path, |M| = cnt.
// A payment plan is a partition M = G + B where G is paid with gold (one coin
// each) and B with silver (C_j each). Feasible iff |G| <= X and sum(B) <= Y.
// Gold left = X - |G|, so we minimize |G| over feasible plans.
//
// Lemma 1. For a fixed t, the minimum achievable sum(B) with |B| = t is the sum
// of the t smallest elements of M. Proof: if B differs from the t smallest, swap
// some b in B with a smaller a not in B; the sum does not increase. Hence the
// maximum t with sum(B) <= Y is obtained by taking the sorted prefix.
// Therefore minimal |G| = cnt - t*, and the answer is X - (cnt - t*) when that
// is <= X, else -1. (t* = max t such that sum of t smallest values <= Y.)
//
// Lemma 2. Attach to every non-root node v the multiset of gates on the edge
// (parent(v), v). Let pref(v) be the sum of these multisets over root..v (that
// is, gates on the root-v path, with v's own attachment included). Then the
// gates on the S-T path equal pref(S) + pref(T) - 2*pref(lca).
// Proof: a gate on an edge ABOVE the LCA belongs to root-S and root-T paths and
// also to root-lca path, so it is counted 1+1-2 = 0 times; a gate on an edge
// BELOW the LCA belongs to exactly one of the two paths and not to root-lca, so
// it is counted once. Note the coefficient is 2, not 1: the four-term form
// pref(S)+pref(T)-pref(lca)-pref(parent(lca)) is the NODE-weight identity and
// would wrongly keep one copy of every edge above the LCA (a deliberate trap,
// caught by sample 3).
//
// [Data structure]
// Persistent segment tree over the compressed C values. root[v] is built from
// root[parent(v)] by inserting every gate on the parent-v road (several gates
// may share a road, so all of them are inserted). Each node keeps (count, sum).
// A path query descends the three roots simultaneously: the left subtree
// contributes lcnt = cnt(S)+cnt(T)-2*cnt(lca) and lsum likewise.
// This yields t* in O(log m) and cnt in O(1).
//
// [Complexity]
// Build O(m log m + n log n), each query O(log n + log m), total
// O((n + m + q) log(n + m)) time, O(n + m log m) memory.
//
// [Traps checked]
// * Coin limit X may be smaller than the number of gates -> -1, not 0.
// * A road can carry several gates (sample 1: road 2 has costs 9 and 4).
// * Sum of silver never exceeds 1e5 * 1e9 = 1e14, but Y is up to 1e18, so all
//   sums are 64-bit (long long), never int.
// * Empty path multiset -> answer is X (no gold spent), not -1.
// * freopen is not needed: judgeInfo.fileIo is absent for this problem.

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;

static const int MAXN = 100005;
static const int MAXNODE = 2200000;

static int n, m, q;

// ---------- fast input ----------
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc()
{
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline long long readll()
{
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    long long r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    return neg ? -r : r;
}
static inline int readint() { return (int)readll(); }

// ---------- tree adjacency ----------
static int head[MAXN], enxt[MAXN * 2], eto[MAXN * 2], eroad[MAXN * 2], ecnt = 0;
static inline void addedge(int u, int v, int r)
{
    eto[ecnt] = v; eroad[ecnt] = r; enxt[ecnt] = head[u]; head[u] = ecnt++;
}

// ---------- gates grouped by road (CSR) ----------
static int gateRoad[MAXN], gateCost[MAXN];
static int roadCnt[MAXN], roadOff[MAXN + 1], gateByRoad[MAXN];

// ---------- persistent segment tree ----------
static int sl[MAXNODE], sr[MAXNODE], ssz[MAXNODE];
static long long ssum[MAXNODE];
static int suse = 1;  // node 0 is the all-zero null node

static int insert(int prev, int L, int R, int pos, int val)
{
    int cur = suse++;
    sl[cur] = sl[prev]; sr[cur] = sr[prev];
    ssz[cur] = ssz[prev] + 1;
    ssum[cur] = ssum[prev] + (long long)val;
    if (L != R) {
        int mid = (L + R) >> 1;
        if (pos <= mid) sl[cur] = insert(sl[prev], L, mid, pos, val);
        else            sr[cur] = insert(sr[prev], mid + 1, R, pos, val);
    }
    return cur;
}

// ---------- LCA ----------
static const int LOG = 18;  // 2^17 > 1e5
static int up[LOG][MAXN], dep[MAXN], par[MAXN];
static int proot[MAXN];

static int lca(int u, int v)
{
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int d = dep[u] - dep[v];
    for (int k = 0; k < LOG; k++)
        if (d & (1 << k)) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; k--)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

int main()
{
    n = readint(); m = readint(); q = readint();
    for (int i = 0; i <= n + 1; i++) { head[i] = -1; roadCnt[i] = 0; }
    for (int i = 0; i < n - 1; i++) {
        int a = readint(), b = readint();
        addedge(a, b, i + 1);
        addedge(b, a, i + 1);
    }
    for (int j = 0; j < m; j++) {
        gateRoad[j] = readint();
        gateCost[j] = readint();
        roadCnt[gateRoad[j]]++;
    }
    // CSR grouping: gates on the same road become contiguous.
    roadOff[0] = 0;
    for (int r = 1; r <= n - 1; r++) roadOff[r] = roadOff[r - 1] + roadCnt[r - 1];
    {
        static int cur[MAXN];
        for (int r = 0; r <= n; r++) cur[r] = roadOff[r];
        for (int j = 0; j < m; j++) gateByRoad[cur[gateRoad[j]]++] = gateCost[j];
    }
    // coordinate compression of costs
    static int vals[MAXN];
    for (int j = 0; j < m; j++) vals[j] = gateCost[j];
    sort(vals, vals + m);
    int V = (int)(unique(vals, vals + m) - vals);
    if (m == 0) V = 0;

    // root the tree at 1 and build persistent roots
    static int stk[MAXN];
    int top = 0;
    par[1] = 0; dep[1] = 0; proot[1] = 0; up[0][1] = 0;
    stk[top++] = 1;
    static int vis[MAXN];
    for (int i = 0; i <= n; i++) vis[i] = 0;
    vis[1] = 1;
    while (top > 0) {
        int u = stk[--top];
        for (int e = head[u]; e != -1; e = enxt[e]) {
            int v = eto[e];
            if (vis[v]) continue;
            vis[v] = 1;
            par[v] = u;
            dep[v] = dep[u] + 1;
            up[0][v] = u;
            for (int k = 1; k < LOG; k++) up[k][v] = up[k - 1][up[k - 1][v]];
            int rt = proot[u];
            int r = eroad[e];
            for (int t = roadOff[r]; t < roadOff[r] + roadCnt[r]; t++) {
                int c = gateByRoad[t];
                int pos = (int)(lower_bound(vals, vals + V, c) - vals) + 1;
                rt = insert(rt, 1, V, pos, c);
            }
            proot[v] = rt;
            stk[top++] = v;
        }
    }

    // queries
    static char obuf[1 << 22];
    int opos = 0;
    for (int k = 0; k < q; k++) {
        int S = readint(), T = readint();
        long long X = readll(), Y = readll();
        int L = lca(S, T);
        int r1 = proot[S], r2 = proot[T], r3 = proot[L];
        int cntPath = ssz[r1] + ssz[r2] - 2 * ssz[r3];
        long long ans;
        if (cntPath == 0) {
            ans = X;
        } else {
            long long rem = Y;
            long long take = 0;
            int lo = 1, hi = V;
            int a1 = r1, a2 = r2, a3 = r3;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                int b1 = sl[a1], b2 = sl[a2], b3 = sl[a3];
                long long lsum = ssum[b1] + ssum[b2] - 2LL * ssum[b3];
                int lcnt = ssz[b1] + ssz[b2] - 2 * ssz[b3];
                if (rem >= lsum) {
                    rem -= lsum;
                    take += lcnt;
                    lo = mid + 1;
                    a1 = sr[a1]; a2 = sr[a2]; a3 = sr[a3];
                } else {
                    hi = mid;
                    a1 = b1; a2 = b2; a3 = b3;
                }
            }
            // leaf: all remaining values equal vals[lo-1]
            int ccnt = ssz[a1] + ssz[a2] - 2 * ssz[a3];
            if (ccnt > 0) {
                long long val = vals[lo - 1];
                long long canTake = rem / val;
                if (canTake > (long long)ccnt) canTake = (long long)ccnt;
                take += canTake;
            }
            long long goldUsed = (long long)cntPath - take;
            ans = (goldUsed > X) ? -1 : (X - goldUsed);
        }
        // append to output buffer
        if (ans < 0) { obuf[opos++] = '-'; ans = -ans; }
        char tmp[24]; int tl = 0;
        if (ans == 0) tmp[tl++] = '0';
        while (ans > 0) { tmp[tl++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
        while (tl > 0) obuf[opos++] = tmp[--tl];
        obuf[opos++] = '\n';
    }
    fwrite(obuf, 1, opos, stdout);
    return 0;
}
