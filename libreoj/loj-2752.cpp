#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

// LOJ 2752 "CCO 2017" Vera and Modern Art
//
// An operation (x,y,v):
//   a = highbit(x), b = highbit(y)
//   paints (x + a*p, y + b*q) for p,q >= 0.
// Query (r,c) asks sum of v over operations with
//   r >= x, r = x (mod a)  and  c >= y, c = y (mod b).
//
// 1D observation: let k = floor(log2 x), a = 2^k, t = x - a.
//   r >= x and r = x (mod a)  <=>  r = t (mod 2^k) and r >= 2^k
//                             <=>  low k bits of r equal t   (minus the single bad value r = t).
// Let S_X(x) = { r : low k bits of r == t }.
// Reversing the low 60 bits of r turns S_X(x) into a prefix interval,
// so S_X(x) is a contiguous interval in bit-reversed order.
//
// Inclusion-exclusion on the two bad single values:
//   ans(r,c) = Full(r,c) - A(r,c) - B(r,c) + C(r,c)
// where
//   Full: point query after 2D rectangle adds on (revR, revC)  -> sweepline + BIT
//   A: ops with t_x == r, summed over c in S_Y(y)             -> grouped sweep
//   B: ops with t_y == c, summed over r in S_X(x)             -> grouped sweep
//   C: ops with t_x == r and t_y == c                         -> aggregated lookup
// Total O((N+Q) log Q).

struct Op {
    ll x, y, v;
    ll kx, tx;      // kx = floorlog(x), tx = x - 2^kx  (bad r value)
    ll ky, ty;      // ky = floorlog(y), ty = y - 2^ky  (bad c value)
    ll lyPrev, ryPrev; // prefix interval of S_Y(y) in rev(c) space
    ll lxPrev, rxPrev; // prefix interval of S_X(x) in rev(r) space
    int lX, rX;     // interval over queries sorted by rev(r)
    int lY, rY;     // interval over queries sorted by rev(c)
};

static inline ll highbit(ll x) {
    ll a = 1;
    while (a * 2 <= x) a *= 2;
    return a;
}

static inline int floorlog2ll(ll x) {
    int k = 0;
    while (x > 1) { x >>= 1; k++; }
    return k;
}

// reverse the low 60 bits of x (x < 2^60)
static inline ull rev60(ull x) {
    x = ((x >> 1) & 0x5555555555555555ULL) | ((x & 0x5555555555555555ULL) << 1);
    x = ((x >> 2) & 0x3333333333333333ULL) | ((x & 0x3333333333333333ULL) << 2);
    x = ((x >> 4) & 0x0F0F0F0F0F0F0F0FULL) | ((x & 0x0F0F0F0F0F0F0F0FULL) << 4);
    x = ((x >> 8) & 0x00FF00FF00FF00FFULL) | ((x & 0x00FF00FF00FF00FFULL) << 8);
    x = ((x >> 16) & 0x0000FFFF0000FFFFULL) | ((x & 0x0000FFFF0000FFFFULL) << 16);
    x = (x >> 32) | (x << 32);
    return x >> 4;
}

// ---------- Fenwick (range add, point query) ----------
struct BIT {
    int n;
    vector<ll> t;
    BIT(int n_) : n(n_), t(n_ + 2, 0) {}
    void add(int i, ll v) { // 1-indexed
        for (; i <= n; i += i & -i) t[i] += v;
    }
    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

struct Event {
    int x;
    int yl, yr; // inclusive 0-indexed positions in sorted-by-rev(c)
    ll v;
    bool operator<(const Event& o) const { return x < o.x; }
};

struct OpKey {
    ll a, b;
    ll v;
    bool operator<(const OpKey& o) const {
        if (a != o.a) return a < o.a;
        return b < o.b;
    }
};

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    vector<Op> ops(N);
    for (int i = 0; i < N; i++) {
        ll x, y, v;
        scanf("%lld %lld %lld", &x, &y, &v);
        Op& o = ops[i];
        o.x = x; o.y = y; o.v = v;
        ll ax = highbit(x), ay = highbit(y);
        o.kx = floorlog2ll(ax);
        o.ky = floorlog2ll(ay);
        o.tx = x - ax;
        o.ty = y - ay;
        o.lxPrev = (ll)rev60((ull)o.tx);
        o.rxPrev = o.lxPrev + (((ll)1 << (60 - o.kx)) - 1);
        o.lyPrev = (ll)rev60((ull)o.ty);
        o.ryPrev = o.lyPrev + (((ll)1 << (60 - o.ky)) - 1);
        o.lX = o.rX = o.lY = o.rY = 0;
    }
    vector<ll> qr(Q), qc(Q);
    vector<ll> revR(Q), revC(Q);
    for (int j = 0; j < Q; j++) {
        scanf("%lld %lld", &qr[j], &qc[j]);
        revR[j] = (ll)rev60((ull)qr[j]);
        revC[j] = (ll)rev60((ull)qc[j]);
    }

    vector<ll> ans(Q, 0);

    // ---- sorted orders ----
    vector<int> ordR(Q), ordC(Q);
    for (int j = 0; j < Q; j++) { ordR[j] = j; ordC[j] = j; }
    sort(ordR.begin(), ordR.end(), [&](int a, int b) {
        if (revR[a] != revR[b]) return revR[a] < revR[b];
        return a < b;
    });
    sort(ordC.begin(), ordC.end(), [&](int a, int b) {
        if (revC[a] != revC[b]) return revC[a] < revC[b];
        return a < b;
    });
    vector<ll> sortedRevR(Q), sortedRevC(Q);
    vector<int> posR(Q), posC(Q);
    for (int i = 0; i < Q; i++) {
        sortedRevR[i] = revR[ordR[i]];
        posR[ordR[i]] = i;
        sortedRevC[i] = revC[ordC[i]];
        posC[ordC[i]] = i;
    }

    // ---- compute intervals of each op over sorted query positions ----
    vector<Event> events;
    events.reserve(2 * (size_t)N);
    for (int i = 0; i < N; i++) {
        Op& o = ops[i];
        int l = (int)(lower_bound(sortedRevR.begin(), sortedRevR.end(), o.lxPrev) - sortedRevR.begin());
        int r = (int)(upper_bound(sortedRevR.begin(), sortedRevR.end(), o.rxPrev) - sortedRevR.begin()) - 1;
        o.lX = l; o.rX = r;
        int ly = (int)(lower_bound(sortedRevC.begin(), sortedRevC.end(), o.lyPrev) - sortedRevC.begin());
        int ry = (int)(upper_bound(sortedRevC.begin(), sortedRevC.end(), o.ryPrev) - sortedRevC.begin()) - 1;
        o.lY = ly; o.rY = ry;
    }

    // ---- Full: 2D rectangle add on (posR, posC), point query ----
    for (int i = 0; i < N; i++) {
        const Op& o = ops[i];
        if (o.lX > o.rX || o.lY > o.rY) continue;
        Event e1; e1.x = o.lX; e1.yl = o.lY; e1.yr = o.rY; e1.v = o.v;
        events.push_back(e1);
        if (o.rX + 1 < Q) {
            Event e2; e2.x = o.rX + 1; e2.yl = o.lY; e2.yr = o.rY; e2.v = -o.v;
            events.push_back(e2);
        }
    }
    sort(events.begin(), events.end());
    BIT bit(Q);
    // query index at each x position is ordR[x]
    size_t ep = 0;
    for (int x = 0; x < Q; x++) {
        while (ep < events.size() && events[ep].x == x) {
            const Event& e = events[ep];
            bit.add(e.yl + 1, e.v);
            if (e.yr + 2 <= Q) bit.add(e.yr + 2, -e.v);
            ep++;
        }
        // query at position x in X-order
        int j = ordR[x];
        ans[j] += bit.sum(posC[j] + 1);
    }
    // if events with x == Q (never created since rX+1 < Q condition)
    // (No events at x >= Q by construction.)

    // ---- A: ops with tx == r, c in S_Y(y) ----
    {
        vector<int> ordQA(Q);
        for (int j = 0; j < Q; j++) ordQA[j] = j;
        sort(ordQA.begin(), ordQA.end(), [&](int a, int b) {
            if (qr[a] != qr[b]) return qr[a] < qr[b];
            if (revC[a] != revC[b]) return revC[a] < revC[b];
            return a < b;
        });
        vector<int> ordOp(N);
        for (int i = 0; i < N; i++) ordOp[i] = i;
        sort(ordOp.begin(), ordOp.end(), [&](int a, int b) {
            if (ops[a].tx != ops[b].tx) return ops[a].tx < ops[b].tx;
            return a < b;
        });
        vector<ll> diff(Q + 1, 0);
        int p = 0;
        int i = 0;
        while (p < Q) {
            int qL = p;
            ll rval = qr[ordQA[p]];
            while (p < Q && qr[ordQA[p]] == rval) p++;
            int qR = p; // exclusive
            // advance ops to tx >= rval
            while (i < N && ops[ordOp[i]].tx < rval) i++;
            if (i < N && ops[ordOp[i]].tx == rval) {
                int iL = i;
                while (i < N && ops[ordOp[i]].tx == rval) i++;
                int iR = i;
                // within [qL,qR), revC[ordQA[pos]] is sorted ascending
                for (int t = iL; t < iR; t++) {
                    const Op& o = ops[ordOp[t]];
                    // lower_bound for o.lyPrev
                    int lo = qL, hi = qR;
                    while (lo < hi) {
                        int mid = (lo + hi) >> 1;
                        if (revC[ordQA[mid]] >= o.lyPrev) hi = mid; else lo = mid + 1;
                    }
                    int L = lo;
                    lo = qL; hi = qR;
                    while (lo < hi) {
                        int mid = (lo + hi) >> 1;
                        if (revC[ordQA[mid]] > o.ryPrev) hi = mid; else lo = mid + 1;
                    }
                    int R = lo - 1;
                    if (L <= R) {
                        diff[L] += o.v;
                        diff[R + 1] -= o.v;
                    }
                }
                ll cur = 0;
                for (int t = qL; t < qR; t++) {
                    cur += diff[t];
                    ans[ordQA[t]] -= cur;
                }
                for (int t = qL; t <= qR; t++) diff[t] = 0;
                if (qR < Q) diff[qR] = 0;
            }
        }
    }

    // ---- B: ops with ty == c, r in S_X(x) ----
    {
        vector<int> ordQB(Q);
        for (int j = 0; j < Q; j++) ordQB[j] = j;
        sort(ordQB.begin(), ordQB.end(), [&](int a, int b) {
            if (qc[a] != qc[b]) return qc[a] < qc[b];
            if (revR[a] != revR[b]) return revR[a] < revR[b];
            return a < b;
        });
        vector<int> ordOp(N);
        for (int i = 0; i < N; i++) ordOp[i] = i;
        sort(ordOp.begin(), ordOp.end(), [&](int a, int b) {
            if (ops[a].ty != ops[b].ty) return ops[a].ty < ops[b].ty;
            return a < b;
        });
        vector<ll> diff(Q + 1, 0);
        int p = 0;
        int i = 0;
        while (p < Q) {
            int qL = p;
            ll cval = qc[ordQB[p]];
            while (p < Q && qc[ordQB[p]] == cval) p++;
            int qR = p;
            while (i < N && ops[ordOp[i]].ty < cval) i++;
            if (i < N && ops[ordOp[i]].ty == cval) {
                int iL = i;
                while (i < N && ops[ordOp[i]].ty == cval) i++;
                int iR = i;
                for (int t = iL; t < iR; t++) {
                    const Op& o = ops[ordOp[t]];
                    int lo = qL, hi = qR;
                    while (lo < hi) {
                        int mid = (lo + hi) >> 1;
                        if (revR[ordQB[mid]] >= o.lxPrev) hi = mid; else lo = mid + 1;
                    }
                    int L = lo;
                    lo = qL; hi = qR;
                    while (lo < hi) {
                        int mid = (lo + hi) >> 1;
                        if (revR[ordQB[mid]] > o.rxPrev) hi = mid; else lo = mid + 1;
                    }
                    int R = lo - 1;
                    if (L <= R) {
                        diff[L] += o.v;
                        diff[R + 1] -= o.v;
                    }
                }
                ll cur = 0;
                for (int t = qL; t < qR; t++) {
                    cur += diff[t];
                    ans[ordQB[t]] -= cur;
                }
                for (int t = qL; t <= qR; t++) diff[t] = 0;
            }
        }
    }

    // ---- C: ops with tx == r and ty == c ----
    {
        vector<OpKey> agg;
        agg.reserve(N);
        for (int i = 0; i < N; i++) {
            OpKey k;
            k.a = ops[i].tx; k.b = ops[i].ty; k.v = ops[i].v;
            agg.push_back(k);
        }
        sort(agg.begin(), agg.end());
        vector<OpKey> ag2;
        ag2.reserve(agg.size());
        for (size_t i = 0; i < agg.size();) {
            size_t j = i;
            ll s = 0;
            while (j < agg.size() && agg[j].a == agg[i].a && agg[j].b == agg[i].b) {
                s += agg[j].v; j++;
            }
            OpKey k; k.a = agg[i].a; k.b = agg[i].b; k.v = s;
            ag2.push_back(k);
            i = j;
        }
        vector<int> ordQ(Q);
        for (int j = 0; j < Q; j++) ordQ[j] = j;
        sort(ordQ.begin(), ordQ.end(), [&](int a, int b) {
            if (qr[a] != qr[b]) return qr[a] < qr[b];
            if (qc[a] != qc[b]) return qc[a] < qc[b];
            return a < b;
        });
        size_t p = 0;
        for (int t = 0; t < Q; ) {
            int j = ordQ[t];
            ll rv = qr[j], cv = qc[j];
            while (p < ag2.size() && (ag2[p].a < rv || (ag2[p].a == rv && ag2[p].b < cv))) p++;
            ll add = 0;
            if (p < ag2.size() && ag2[p].a == rv && ag2[p].b == cv) add = ag2[p].v;
            while (t < Q && qr[ordQ[t]] == rv && qc[ordQ[t]] == cv) {
                ans[ordQ[t]] += add;
                t++;
            }
        }
    }

    // ---- output ----
    for (int j = 0; j < Q; j++) printf("%lld\n", ans[j]);
    return 0;
}
