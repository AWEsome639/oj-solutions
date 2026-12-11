// bzoj#P2653 middle  (BZOJ 2653 = Luogu P2839)
//
// For a threshold x put b_i = +1 when a_i >= x, otherwise -1.  If a
// subarray has length L and contains c elements >= x, its sum is
// 2c - L.  The statement's median is the sorted element with 0-based
// index floor(L/2), so median >= x  <=>  c >= L - floor(L/2).
// For even L this is 2c-L >= 0, for odd L it is 2c-L >= 1; since
// 2c-L has the parity of L, both cases are exactly "sum >= 0".
//
// Therefore answer = largest x such that some valid subarray has sum
// >= 0.  A query picks l in [a,b] and r in [c,d]; because b <= c the
// best value is
//     maxsuffix(a,b) + sum(b+1,c-1) + maxprefix(c,d).
//
// Persistent segment trees over positions: version t stores the signs
// for threshold vals[t].  Version 0 is all +1; moving from version t-1
// to t flips every position whose value equals vals[t-1] from +1 to -1.
// A binary search over t answers each query in O(log n) range queries.
//
// Node pool (criterion 615): 2n-1 nodes for the initial all-ones tree
// plus n * (ceil(log2 n)+1) nodes for the n point updates, i.e. it is
// sized by the number of updates, not by n alone.

#include <cstdio>
#include <algorithm>

using namespace std;

static const int MAXN = 20005;
static const int MAXNODE = 420005;
static int n, nv;
static int a[MAXN], vals[MAXN], ord[MAXN];
static int lc[MAXNODE], rc[MAXNODE], sm[MAXNODE], pf[MAXNODE], sf[MAXNODE];
static int tot, root[MAXN];

static int build(int l, int r) {
    int id = ++tot;
    int len = r - l + 1;
    sm[id] = len;
    pf[id] = len;
    sf[id] = len;
    if (l < r) {
        int m = (l + r) >> 1;
        lc[id] = build(l, m);
        rc[id] = build(m + 1, r);
    }
    return id;
}

static inline void pull(int id) {
    int L = lc[id], R = rc[id];
    sm[id] = sm[L] + sm[R];
    int v = pf[L], w = sm[L] + pf[R];
    pf[id] = v > w ? v : w;
    v = sf[R];
    w = sm[R] + sf[L];
    sf[id] = v > w ? v : w;
}

static int update(int p, int l, int r, int pos, int val) {
    int id = ++tot;
    lc[id] = lc[p];
    rc[id] = rc[p];
    if (l == r) {
        sm[id] = val;
        pf[id] = val;
        sf[id] = val;
        return id;
    }
    int m = (l + r) >> 1;
    if (pos <= m) lc[id] = update(lc[p], l, m, pos, val);
    else rc[id] = update(rc[p], m + 1, r, pos, val);
    pull(id);
    return id;
}

struct Res {
    int s, p, q;
};

static Res query(int id, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        Res z;
        z.s = sm[id];
        z.p = pf[id];
        z.q = sf[id];
        return z;
    }
    int m = (l + r) >> 1;
    if (qr <= m) return query(lc[id], l, m, ql, qr);
    if (ql > m) return query(rc[id], m + 1, r, ql, qr);
    Res A = query(lc[id], l, m, ql, qr);
    Res B = query(rc[id], m + 1, r, ql, qr);
    Res C;
    C.s = A.s + B.s;
    C.p = A.p > A.s + B.p ? A.p : A.s + B.p;
    C.q = B.q > B.s + A.q ? B.q : B.s + A.q;
    return C;
}

static int qa, qb, qc, qd;

static bool feasible(int t) {
    Res A = query(root[t], 0, n - 1, qa, qb);
    int mid;
    if (qb < qc) {
        if (qb + 1 <= qc - 1) {
            Res B = query(root[t], 0, n - 1, qb + 1, qc - 1);
            mid = B.s;
        } else {
            mid = 0;
        }
    } else {
        // Defensive only: the statement guarantees qa < qb < qc < qd,
        // so qb == qc cannot happen on valid input.  Subtract the
        // double-counted position qb when the middle is empty.
        mid = a[qb] >= vals[t] ? -1 : 1;
    }
    Res C = query(root[t], 0, n - 1, qc, qd);
    return A.q + mid + C.p >= 0;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        ord[i] = i;
    }
    sort(ord, ord + n, [](int x, int y) { return a[x] < a[y]; });
    nv = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || a[ord[i]] != a[ord[i - 1]]) vals[nv++] = a[ord[i]];
    }
    tot = 0;
    root[0] = build(0, n - 1);
    int p = 0;
    for (int t = 1; t < nv; ++t) {
        int rt = root[t - 1];
        while (p < n && a[ord[p]] == vals[t - 1]) {
            rt = update(rt, 0, n - 1, ord[p], -1);
            ++p;
        }
        root[t] = rt;
    }

    int qn;
    scanf("%d", &qn);
    long long last = 0;
    long long raw[4];
    int q[4];
    while (qn-- > 0) {
        for (int i = 0; i < 4; ++i) scanf("%lld", &raw[i]);
        for (int i = 0; i < 4; ++i) {
            long long v = (raw[i] + last) % n;
            if (v < 0) v += n;
            q[i] = (int)v;
        }
        sort(q, q + 4);
        qa = q[0];
        qb = q[1];
        qc = q[2];
        qd = q[3];
        int lo = 0, hi = nv - 1, best = 0;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (feasible(mid)) {
                best = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        int ans = vals[best];
        printf("%d\n", ans);
        last = ans;
    }
    return 0;
}
