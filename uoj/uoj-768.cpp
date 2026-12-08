#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXB = 1 << 20;
static char ibuf[MAXB];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, MAXB, stdin); ipos = 0; if (!ilen) return -1; }
    return ibuf[ipos++];
}
static inline bool rdInt(int &x) {
    int c = gc(); while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int s = 1; if (c == '-') { s = -1; c = gc(); }
    x = 0; while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    x *= s; return true;
}

struct Con { int l, r, v; };
static Con cons_[1000005];
static int nd[1000005];
static int f_[1000005];
static int head_[1000005], nxt_[1000005];
static int lw[1000005];
static int vals_[1000005];

static int find_(int x) { while (f_[x] != x) { f_[x] = f_[f_[x]]; x = f_[x]; } return x; }

/* segment tree: range add, range MIN + smallest argmin */
struct Seg {
    int n;
    vector<int> mx, lz, pos;
    void init(int n_) {
        n = n_; int sz = 4 * n + 4;
        mx.assign(sz, 0); lz.assign(sz, 0); pos.assign(sz, 0);
        build(1, 1, n);
    }
    void build(int o, int l, int r) {
        pos[o] = l;
        if (l == r) { mx[o] = 0; return; }
        int mid = (l + r) >> 1; build(o << 1, l, mid); build(o << 1 | 1, mid + 1, r);
        pos[o] = pos[o << 1];
    }
    inline void apply(int o, int v) { mx[o] += v; lz[o] += v; }
    inline void push(int o) { if (lz[o]) { apply(o << 1, lz[o]); apply(o << 1 | 1, lz[o]); lz[o] = 0; } }
    void add(int o, int l, int r, int ql, int qr, int v) {
        if (ql > qr) return;
        if (ql <= l && r <= qr) { apply(o, v); return; }
        push(o); int mid = (l + r) >> 1;
        if (ql <= mid) add(o << 1, l, mid, ql, qr, v);
        if (qr > mid) add(o << 1 | 1, mid + 1, r, ql, qr, v);
        if (mx[o << 1] <= mx[o << 1 | 1]) { mx[o] = mx[o << 1]; pos[o] = pos[o << 1]; }
        else { mx[o] = mx[o << 1 | 1]; pos[o] = pos[o << 1 | 1]; }
    }
    /* returns index of maximum over [ql,qr] (smallest index on tie) */
    pair<int,int> qry(int o, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return make_pair(mx[o], pos[o]);
        push(o); int mid = (l + r) >> 1;
        if (qr <= mid) return qry(o << 1, l, mid, ql, qr);
        if (ql > mid) return qry(o << 1 | 1, mid + 1, r, ql, qr);
        pair<int,int> L = qry(o << 1, l, mid, ql, qr), R = qry(o << 1 | 1, mid + 1, r, ql, qr);
        if (L.first <= R.first) return L; return R;
    }
};

struct BIT {
    int n; vector<int> t;
    void init(int n_) { n = n_; t.assign(n + 2, 0); }
    void add(int i, int v) { for (; i <= n; i += i & -i) t[i] += v; }
    int q(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};

static Seg seg; static BIT bit;

int main() {
    int T; if (!rdInt(T)) return 0;
    if (T < 1 || T > 1000) abort();
    ll sumn = 0, summ = 0;
    while (T--) {
        int n, m; rdInt(n); rdInt(m);
        if (n < 1 || n > 1000000 || m < 1 || m > 1000000) abort();
        sumn += n; summ += m;
        if (sumn > 1000000 || summ > 1000000) abort();
        for (int i = 0; i < m; i++) {
            rdInt(cons_[i].l); rdInt(cons_[i].r); rdInt(cons_[i].v);
            if (cons_[i].l < 1 || cons_[i].l > cons_[i].r || cons_[i].r > n || cons_[i].v < 0) abort();
        }
        /* compress */
        for (int i = 0; i < m; i++) vals_[i] = cons_[i].v;
        sort(vals_, vals_ + m);
        int num = (int)(unique(vals_, vals_ + m) - vals_);
        for (int i = 0; i < m; i++) cons_[i].v = (int)(lower_bound(vals_, vals_ + num, cons_[i].v) - vals_) + 1;

        /* lw[i] = max v covering i, 1 if none */
        for (int i = 0; i <= n + 1; i++) head_[i] = -1;
        for (int i = 0; i < m; i++) { nxt_[i] = head_[cons_[i].l]; head_[cons_[i].l] = i; }
        {
            priority_queue<pair<int,int> > pq;  /* (v, r) */
            for (int i = 1; i <= n; i++) {
                for (int e = head_[i]; e != -1; e = nxt_[e]) pq.push(make_pair(cons_[e].v, cons_[e].r));
                while (!pq.empty() && pq.top().second < i) pq.pop();
                lw[i] = pq.empty() ? 1 : pq.top().first;
            }
        }
        /* sort constraints: v desc, l desc */
        sort(cons_, cons_ + m, [](const Con &a, const Con &b) {
            if (a.v != b.v) return a.v > b.v;
            return a.l > b.l;
        });
        for (int i = 1; i <= n + 1; i++) f_[i] = i;
        for (int i = 1; i <= n; i++) nd[i] = 0;
        bool bad = false;
        int p = 0;
        while (p < m) {
            int q = p; int v = cons_[p].v;
            while (q < m && cons_[q].v == v) q++;
            int lst = 0;
            for (int k = p; k < q; k++) {
                int l = cons_[k].l, r = cons_[k].r;
                if (l <= lst && lst <= r) continue;
                int t = find_(l);
                if (t > r) { bad = true; break; }
                nd[t] = v; lst = t;
            }
            if (bad) break;
            for (int k = p; k < q; k++) {
                int t = find_(cons_[k].l);
                while (t <= cons_[k].r) { f_[t] = t + 1; t = find_(t); }
            }
            p = q;
        }
        if (bad) { puts("-1"); continue; }

        /* greedy fix-up */
        seg.init(num);
        for (int i = 1; i <= n; i++) if (nd[i]) seg.add(1, 1, num, nd[i] + 1, num, 1);
        for (int i = 1; i <= n; i++) {
            if (nd[i]) {
                seg.add(1, 1, num, nd[i] + 1, num, -1);
                seg.add(1, 1, num, 1, nd[i] - 1, 1);
            } else {
                int lo = lw[i];
                int v = seg.qry(1, 1, num, lo, num).second;
                nd[i] = v;
                seg.add(1, 1, num, 1, v - 1, 1);
            }
        }
        /* inversions */
        bit.init(num);
        ll res = 0;
        for (int i = 1; i <= n; i++) { res += (ll)(i - 1) - bit.q(nd[i]); bit.add(nd[i], 1); }
        printf("%lld\n", res);
    }
    return 0;
}
