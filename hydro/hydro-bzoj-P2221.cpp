/*
 * bzoj P2221 [Jsoi2009] interview test
 * Query answer for [l,r]: min |x-y| over two DIFFERENT values in the range
 * (judge semantics: equal values do not give 0; duplicates count once).
 * Original "duplicates give 0" version got WA 70 with "read 0, expected 3".
 *
 * Method (uses the promised "all data purely random"):
 *   sweep right endpoint r, hang queries on r.
 *   For each r enumerate record positions p with 0 < |a[r]-a[p]| strictly
 *   less than the best positive distance so far; each record (p,d) means
 *   "every query with left end <= p can answer <= d", added as a point
 *   update into a reversed-index Fenwick (prefix min).  Query (l,R) is
 *   answered at r=R by a prefix min.
 *   Records are found by scanning the nearest SCAN positions directly, then
 *   jumping with a value-rank segment tree storing the max inserted position
 *   per value rank.  One range query gives the next candidate; if its value
 *   equals a[r] (an equal-value pair, which must be ignored under the judge
 *   semantics), the two side ranges [lo, rkR-1] and [rkR+1, hi] are queried.
 *   Expected O(n log n) records (1.1e6 at n=1e5), O((n log n + Q) log n).
 */
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 100005;
static const int TREE = 262150;
static const int SCAN = 96;
static const ll INF = (ll)4000000000000000000LL;

static char *ipos, *iend;
static char ibuf[1 << 24];

static inline void loadAll() {
    size_t got = fread(ibuf, 1, sizeof(ibuf), stdin);
    ipos = ibuf;
    iend = ibuf + got;
}

static inline bool readInt(ll &out) {
    char *p = ipos;
    while (p < iend && (*p < '0' || *p > '9') && *p != '-') p++;
    if (p >= iend) { ipos = p; return false; }
    bool neg = false;
    if (*p == '-') { neg = true; p++; }
    ll v = 0;
    while (p < iend && *p >= '0' && *p <= '9') { v = v * 10 + (*p - '0'); p++; }
    ipos = p;
    out = neg ? -v : v;
    return true;
}

int n;
int qn;
ll a[MAXN];          /* 1-indexed values */
ll vals[MAXN];       /* sorted unique values, 1-indexed */
int m;               /* number of distinct values */

/* segment tree over value ranks: maximum inserted position in a rank range */
int szv;
int tmax[TREE];

static inline void updMax(int rank0, int pos) {
    int p = szv + rank0;
    tmax[p] = pos;
    for (p >>= 1; p >= 1; p >>= 1) {
        int v = tmax[p << 1];
        if (tmax[p << 1 | 1] > v) v = tmax[p << 1 | 1];
        if (tmax[p] == v) break;
        tmax[p] = v;
    }
}

static inline int qryMax(int L0, int R0) {
    int res = 0;
    int l = szv + L0, r = szv + R0;
    while (l <= r) {
        int tl = (l & 1);
        int v1 = tmax[l];
        res = (tl & (v1 > res)) ? v1 : res;
        l += tl;
        int tr = ((r + 1) & 1);
        int v2 = tmax[r];
        res = (tr & (v2 > res)) ? v2 : res;
        r -= tr;
        l >>= 1; r >>= 1;
    }
    return res;
}

/* Fenwick tree for prefix-min over reversed positions: job at p is idx n-p+1 */
int fwN;
ll fw[TREE];

static inline void jobAdd(int p, ll v) {
    int i = fwN - p + 1;
    for (; i <= fwN; i += i & -i) fw[i] = (fw[i] < v) ? fw[i] : v;
}

static inline ll ansAt(int l) {
    ll res = INF;
    int i = fwN - l + 1;
    for (; i > 0; i -= i & -i) res = (fw[i] < res) ? fw[i] : res;
    return res;
}

static int ql[MAXN], qr[MAXN], qnxt[MAXN], qhead[MAXN + 2];
static ll ans[MAXN];

/* first rank in [lo, hi] (1-indexed) with vals[rank] >= key; hi+1 if none */
static inline int firstGE(ll key, int lo, int hi) {
    int res = hi + 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        int ge = (vals[mid] >= key);
        res = ge ? mid : res;
        lo = ge ? lo : mid + 1;
        hi = ge ? mid - 1 : hi;
    }
    return res;
}

/* last rank in [lo, hi] (1-indexed) with vals[rank] <= key; lo-1 if none */
static inline int lastLE(ll key, int lo, int hi) {
    int res = lo - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        int le = (vals[mid] <= key);
        res = le ? mid : res;
        lo = le ? mid + 1 : lo;
        hi = le ? hi : mid - 1;
    }
    return res;
}

int main() {
    loadAll();
    ll tmp;
    if (!readInt(tmp)) return 0;
    n = (int)tmp;
    if (!readInt(tmp)) return 0;
    qn = (int)tmp;
    for (int i = 1; i <= n; i++) {
        if (!readInt(tmp)) tmp = 0;
        a[i] = tmp;
    }

    for (int i = 1; i <= n; i++) vals[i] = a[i];
    sort(vals + 1, vals + n + 1);
    m = 0;
    for (int i = 1; i <= n; i++)
        if (i == 1 || vals[i] != vals[i - 1]) vals[++m] = vals[i];

    static int rk[MAXN];
    for (int i = 1; i <= n; i++) rk[i] = firstGE(a[i], 1, m);

    szv = 1;
    while (szv < (m > 0 ? m : 1)) szv <<= 1;
    for (int i = 0; i < szv * 2; i++) tmax[i] = 0;

    fwN = (n > 0 ? n : 1);
    for (int i = 0; i <= fwN; i++) fw[i] = INF;

    for (int i = 0; i <= n + 1; i++) qhead[i] = -1;
    for (int i = 0; i < qn; i++) {
        readInt(tmp); ql[i] = (int)tmp;
        readInt(tmp); qr[i] = (int)tmp;
        qnxt[i] = qhead[qr[i]];
        qhead[qr[i]] = i;
        ans[i] = 0;
    }

    int maxR = 1;
    for (int i = 0; i < qn; i++) if (qr[i] > maxR) maxR = qr[i];
    if (maxR > n) maxR = n;
    for (int r = 2; r <= maxR; r++) {
        /* insert position r-1 */
        {
            int rk = firstGE(a[r - 1], 1, m) - 1;
            updMax(rk, r - 1);
        }
        /* records: only positions with 0 < |a[r]-a[q]| < best (de-duplicated) */
        ll best = INF;
        int p = r - 1;
        int done = 0;
        int Lb = 1, Rb = m;      /* value window narrows monotonically */
        int rkR = rk[r];
        while (p >= 1) {
            int lim = p - SCAN + 1;
            if (lim < 1) lim = 1;
            for (int q = p; q >= lim; q--) {
                ll d = a[r] - a[q];
                if (d < 0) d = -d;
                if (d > 0 && d < best) {
                    best = d;
                    jobAdd(q, d);
                    if (best == 1) { done = 1; break; }
                }
            }
            if (done) break;
            p = lim - 1;
            if (p < 1) break;
            /* window: values v with 0 < |a[r]-v| < best */
            int lo, hi;
            if (best == INF) {
                lo = Lb;
                hi = Rb;
            } else {
                lo = firstGE(a[r] - best + 1, Lb, Rb);
                if (lo > Rb) break;
                hi = lastLE(a[r] + best - 1, lo, Rb);
                if (hi < lo) break;
            }
            int q2 = qryMax(lo - 1, hi - 1);
            if (q2 != 0 && a[q2] == a[r]) {
                /* the nearest-by-position candidate is an equal value: exclude its rank */
                int x1 = (rkR - 1 >= lo) ? qryMax(lo - 1, rkR - 2) : 0;
                int x2 = (rkR + 1 <= hi) ? qryMax(rkR, hi - 1) : 0;
                q2 = (x1 > x2) ? x1 : x2;
            }
            if (q2 == 0 || q2 > p) break;
            ll d2 = a[r] - a[q2];
            if (d2 < 0) d2 = -d2;
            if (d2 <= 0) break;
            best = d2;
            jobAdd(q2, d2);
            Lb = lo;
            Rb = hi;
            p = q2 - 1;
        }
        for (int qi = qhead[r]; qi != -1; qi = qnxt[qi])
            ans[qi] = ansAt(ql[qi]);
    }

    {
        size_t cap = (size_t)qn * 24 + 64;
        char *buf = (char *)malloc(cap);
        size_t len = 0;
        for (int i = 0; i < qn; i++) {
            ll v = ans[i];
            if (v == INF) v = 0;
            char s[24];
            int t = 0;
            if (v == 0) s[t++] = '0';
            while (v > 0) { s[t++] = (char)('0' + (int)(v % 10)); v /= 10; }
            if (len + (size_t)t + 1 > cap) { fwrite(buf, 1, len, stdout); len = 0; }
            while (t > 0) buf[len++] = s[--t];
            buf[len++] = '\n';
        }
        fwrite(buf, 1, len, stdout);
        free(buf);
    }
    return 0;
}
