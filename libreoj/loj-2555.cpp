// LOJ 2555 / CTSC 2018 "Mixed Juice"
//
// Problem. We have n juices: juice i has deliciousness d_i, price p_i per
// liter and an upper limit l_i liters. A blended bottle's deliciousness is the
// MINIMUM d_i among used juices. m kids ask (g_j = money budget, L_j = liters
// wanted). For each kid output the maximum achievable deliciousness, or -1 if
// the demand cannot be satisfied at all.
//
// Model. For a fixed threshold t, only juices with d_i >= t may be used, and
// the cheapest way to obtain L liters is to buy greedily from the cheapest
// price upwards. Let cost(P) be that minimum cost for a set P of juices.
// cost is monotone: P subset Q  =>  cost(P) >= cost(Q). So if we sort juices
// by d descending and look at prefixes P(1) .. P(n), cost(P(i)) is
// NON-INCREASING in i. The reachable deliciousness values therefore form an
// upward closed set in prefix order, and the answer for a query is d of the
// smallest prefix i whose cost is <= g, provided that prefix can even hold
// L liters total.
//
// Proof sketch of "answer = d of smallest feasible prefix":
//   Let i* = min { i : vol(P(i)) >= L and cost(P(i)) <= g }.
//   For t = d of juice i*, { juices with d >= t } is a superset of P(i*), so
//   cost <= cost(P(i*)) <= g and it holds enough liters; t is attainable.
//   For any t' > t, { d >= t' } is contained in P(i*-1) (ties in d only make
//   that set smaller than or equal to P(i*)'s value, and i* is the FIRST
//   feasible index so P(i*-1) is infeasible), hence cost(P) > g or volume is
//   short, so t' is unattainable. Ties: if d_{i*-1} == d_{i*}, then both
//   prefixes share the same t, so the answer value is unchanged.
//
// Data structure. Persistent segment tree keyed by price rank (1..V, V distinct
// prices). Version i inserts all juices of prefix P(i). Each node stores
//   vol = sum of l over its price range,
//   cst = sum of l*p over its price range.
// The "buy L liters as cheaply as possible" walk descends preferring the left
// (cheaper) child: if vol(left) >= need, go left; else take all of the left
// child, subtract its volume, add its cost, and go right. O(log V) per query.
// Binary search over i costs another log n. Total O((n + m log n) log V).
//
// Overflow audit: sum l_i <= 1e5 * 1e5 = 1e10 liters; sum l_i*p_i <= 1e10*1e5
// = 1e15 money, both fit in int64. L and g are up to 1e18, so L is compared
// against total volume BEFORE the walk, which keeps `need` <= 1e10 inside it.
//
// No freopen: judgeInfo.fileIo is empty for this problem.

#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int MAXN = 100005;
static const int MAXNODE = 2100005;

int lc[MAXNODE], rc[MAXNODE];
int root[MAXN];
long long vol[MAXNODE];   // liters available in this subtree's version
long long cst[MAXNODE];   // money for all those liters
int tot;

struct Juice { int d, p, l; } a[MAXN];
int px[MAXN], pxn;

bool cmpD(const Juice &x, const Juice &y) { return x.d > y.d; }

// persistent insert: clone the root-to-leaf path of `pre`, add (addl, addc)
int update(int pre, int l, int r, int pos, int addl, long long addc) {
    int cur = ++tot;
    lc[cur] = lc[pre];
    rc[cur] = rc[pre];
    vol[cur] = vol[pre] + addl;
    cst[cur] = cst[pre] + addc;
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[cur] = update(lc[pre], l, mid, pos, addl, addc);
    else            rc[cur] = update(rc[pre], mid + 1, r, pos, addl, addc);
    return cur;
}

// minimum money to buy `need` liters from version v (caller guarantees
// vol[v] >= need). Greedy from the cheapest price up.
long long query(int v, int l, int r, long long need) {
    long long res = 0;
    int cur = v;
    while (l < r) {
        int mid = (l + r) >> 1;
        int L = lc[cur];
        if (vol[L] >= need) {
            cur = L;
            r = mid;
        } else {
            res += cst[L];
            need -= vol[L];
            cur = rc[cur];
            l = mid + 1;
        }
    }
    // leaf: every liter here costs px[l-1] (rank l is 1-based, px is 0-based)
    res += need * (long long)px[l - 1];
    return res;
}

static char ibuf[1 << 16];
static int ilen, ipos;

inline int gc() {
    if (ipos >= ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

// reads any non-negative integer up to 1e18; returns false on EOF
inline bool readInt(long long &x) {
    int c = gc();
    if (c < 0) return false;
    while (c < '0' || c > '9') {
        if (c < 0) return false;
        c = gc();
    }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return true;
}

int main() {
    long long xn, xm;
    if (!readInt(xn)) return 0;
    readInt(xm);
    int n = (int)xn, m = (int)xm;
    for (int i = 0; i < n; i++) {
        long long d, p, l;
        readInt(d); readInt(p); readInt(l);
        a[i].d = (int)d; a[i].p = (int)p; a[i].l = (int)l;
        px[i] = (int)p;
    }
    sort(px, px + n);
    pxn = (int)(unique(px, px + n) - px);
    sort(a, a + n, cmpD);

    tot = 0;
    root[0] = 0;                  // node 0 is the all-zero null node
    for (int i = 0; i < n; i++) {
        int rk = (int)(lower_bound(px, px + pxn, a[i].p) - px) + 1;
        root[i + 1] = update(root[i], 1, pxn, rk, a[i].l,
                             (long long)a[i].l * a[i].p);
    }
    long long totalVol = vol[root[n]];

    for (int j = 0; j < m; j++) {
        long long g, L;
        if (!readInt(g)) break;
        if (!readInt(L)) break;
        if (L > totalVol) { puts("-1"); continue; }
        // smallest prefix i in [1,n] with enough volume and cost <= g
        int lo = 1, hi = n, ans = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            bool ok;
            if (vol[root[mid]] < L) ok = false;         // not enough liters yet
            else ok = (query(root[mid], 1, pxn, L) <= g);
            if (ok) { ans = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        if (ans < 0) puts("-1");
        else printf("%d\n", a[ans - 1].d);
    }
    return 0;
}
