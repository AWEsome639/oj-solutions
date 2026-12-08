// UOJ #170 Picks loves segment tree VIII  (standard IO)
// Model: B_i = running MIN of A_i over time, C_i = running MAX of A_i over time.
//        => type4 = min of B = min over (i,t) of A_i(t);  type6 = max of C likewise.
// DS   : lazy segment tree over positions; a fully covered node applies an op in O(1):
//          add  c : mn+=c mx+=c, hmn=min(hmn,mn) hmx=max(hmx,mx)
//          chmin e : only elements > e move; their new value is e
//                    => mx=min(mx,e), mn=min(mn,e), hmn=min(hmn,mn), hmx untouched
//          chmax d : symmetric (hmx=max(hmx,mx), hmn untouched)
//        Deferred ops are kept as a chronological list per node (consecutive adds
//        compressed only when they can be merged exactly) and replayed in order on
//        pushdown, so history is exact.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

using namespace std;

static const int MAXN = 500000;
static const int INF  = 0x3f3f3f3f;

static int n, m, sz;
static int *mn, *mx, *hmn, *hmx;
static vector<int64_t> *tagbuf;

// ---- fast input -------------------------------------------------------------
static char ibuf[1 << 16];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen == 0) return -1; }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '-' || c > '9')) c = gc();
    if (c == -1) { fprintf(stderr, "unexpected EOF\n"); abort(); }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sgn;
}

static inline int64_t enc(int type, int val) { return ((int64_t)val << 2) | (int64_t)type; }
static inline int decType(int64_t c) { return (int)(c & 3); }
static inline int decVal(int64_t c)  { return (int)(c >> 2); }

// apply op `code` to node o; return true iff the node state changed
static inline bool applyNode(int o, int64_t code) {
    int type = decType(code), val = decVal(code);
    if (type == 0) {
        mn[o] += val; mx[o] += val;
        if (mn[o] < hmn[o]) hmn[o] = mn[o];
        if (mx[o] > hmx[o]) hmx[o] = mx[o];
        return true;
    } else if (type == 1) {            // A_i = min(A_i, val)
        if (mx[o] <= val) return false;
        if (mn[o] > val) mn[o] = val;
        mx[o] = val;
        if (mn[o] < hmn[o]) hmn[o] = mn[o];
        return true;
    } else {                           // A_i = max(A_i, val)
        if (mn[o] >= val) return false;
        if (mx[o] < val) mx[o] = val;
        mn[o] = val;
        if (mx[o] > hmx[o]) hmx[o] = mx[o];
        return true;
    }
}

static inline void pushdown(int o) {
    if (tagbuf[o].empty()) return;
    int lc = o << 1, rc = o << 1 | 1;
    for (size_t i = 0; i < tagbuf[o].size(); i++) {
        int64_t c = tagbuf[o][i];
        if (applyNode(lc, c)) tagbuf[lc].push_back(c);
        if (applyNode(rc, c)) tagbuf[rc].push_back(c);
    }
    tagbuf[o].clear();
}

static inline void pull(int o) {
    int lc = o << 1, rc = o << 1 | 1;
    mn[o]  = min(mn[lc],  mn[rc]);
    mx[o]  = max(mx[lc],  mx[rc]);
    hmn[o] = min(hmn[lc], hmn[rc]);
    hmx[o] = max(hmx[lc], hmx[rc]);
}

static void build(int o, int lo, int hi) {
    if (lo == hi) { mn[o] = mx[o] = hmn[o] = hmx[o] = (lo <= n ? 0 : 0); return; }
    int mid = (lo + hi) >> 1;
    build(o << 1, lo, mid); build(o << 1 | 1, mid + 1, hi);
}
static void initLeaf(int o, int lo, int hi, const int *A) {
    if (lo == hi) {
        if (lo <= n) { mn[o] = mx[o] = hmn[o] = hmx[o] = A[lo]; }
        else         { mn[o] = hmn[o] = INF; mx[o] = hmx[o] = -INF; }
        return;
    }
    int mid = (lo + hi) >> 1;
    initLeaf(o << 1, lo, mid, A); initLeaf(o << 1 | 1, mid + 1, hi, A);
    pull(o);
}

// range apply
static void upd(int o, int lo, int hi, int l, int r, int64_t code) {
    if (l <= lo && hi <= r) {
        if (applyNode(o, code)) tagbuf[o].push_back(code);
        return;
    }
    pushdown(o);
    int mid = (lo + hi) >> 1;
    if (l <= mid) upd(o << 1, lo, mid, l, r, code);
    if (r >  mid) upd(o << 1 | 1, mid + 1, hi, l, r, code);
    pull(o);
}

// query: qtype 0 -> mn, 1 -> hmn, 2 -> hmx ; identity depends on direction
static int query(int o, int lo, int hi, int l, int r, int qtype) {
    if (l <= lo && hi <= r) return qtype == 2 ? hmx[o] : (qtype == 1 ? hmn[o] : mn[o]);
    pushdown(o);
    int mid = (lo + hi) >> 1;
    if (qtype == 2) {
        int res = -INF;
        if (l <= mid) res = max(res, query(o << 1, lo, mid, l, r, qtype));
        if (r >  mid) res = max(res, query(o << 1 | 1, mid + 1, hi, l, r, qtype));
        return res;
    } else {
        int res = INF;
        if (l <= mid) res = min(res, query(o << 1, lo, mid, l, r, qtype));
        if (r >  mid) res = min(res, query(o << 1 | 1, mid + 1, hi, l, r, qtype));
        return res;
    }
}

int main() {
    n = readInt(); m = readInt();
    if (n < 1 || n > MAXN || m < 1 || m > MAXN) { fprintf(stderr, "bad n/m\n"); abort(); }
    sz = 1; while (sz < n) sz <<= 1;
    int nodes = sz << 1;
    mn  = (int *)malloc(sizeof(int) * nodes);
    mx  = (int *)malloc(sizeof(int) * nodes);
    hmn = (int *)malloc(sizeof(int) * nodes);
    hmx = (int *)malloc(sizeof(int) * nodes);
    tagbuf = new vector<int64_t>[nodes];
    if (!mn || !mx || !hmn || !hmx) { fprintf(stderr, "oom\n"); abort(); }
    vector<int> A(n + 2);
    for (int i = 1; i <= n; i++) { A[i] = readInt(); if (A[i] < -1000000000 || A[i] > 1000000000) { fprintf(stderr, "bad A\n"); abort(); } }
    initLeaf(1, 1, sz, A.data());
    (void)build;
    for (int q = 0; q < m; q++) {
        int t = readInt();
        if (t < 1 || t > 6) { fprintf(stderr, "bad type\n"); abort(); }
        int l = readInt(), r = readInt();
        if (!(1 <= l && l <= r && r <= n)) { fprintf(stderr, "bad range\n"); abort(); }
        if (t == 1) {
            int c = readInt();
            if (c < -2000 || c > 2000) { fprintf(stderr, "bad c\n"); abort(); }
            upd(1, 1, sz, l, r, enc(0, c));
        } else if (t == 2) {
            int d = readInt();
            if (d < -1000000000 || d > 1000000000) { fprintf(stderr, "bad d\n"); abort(); }
            upd(1, 1, sz, l, r, enc(2, d));
        } else if (t == 5) {
            int e = readInt();
            if (e < -1000000000 || e > 1000000000) { fprintf(stderr, "bad e\n"); abort(); }
            upd(1, 1, sz, l, r, enc(1, e));
        } else if (t == 3) {
            int res = query(1, 1, sz, l, r, 0);
            printf("%d\n", res);
        } else if (t == 4) {
            int res = query(1, 1, sz, l, r, 1);
            printf("%d\n", res);
        } else {
            int res = query(1, 1, sz, l, r, 2);
            printf("%d\n", res);
        }
    }
    return 0;
}
