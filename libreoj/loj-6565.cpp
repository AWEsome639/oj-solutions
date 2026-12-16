#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll INF = (ll)4e18;

int n, m;
vector<ll> a;

struct Node {
    ll sum, mx, mx2, mn, mn2;
    int cmx, cmn;
    ll add;
};
vector<Node> t;

void pull(int p) {
    Node &o = t[p];
    const Node &L = t[p * 2], &R = t[p * 2 + 1];
    o.sum = L.sum + R.sum;
    o.mx = max(L.mx, R.mx);
    o.cmx = (L.mx == o.mx ? L.cmx : 0) + (R.mx == o.mx ? R.cmx : 0);
    o.mx2 = max(L.mx == o.mx ? L.mx2 : L.mx, R.mx == o.mx ? R.mx2 : R.mx);
    o.mn = min(L.mn, R.mn);
    o.cmn = (L.mn == o.mn ? L.cmn : 0) + (R.mn == o.mn ? R.cmn : 0);
    o.mn2 = min(L.mn == o.mn ? L.mn2 : L.mn, R.mn == o.mn ? R.mn2 : R.mn);
}

void applyAdd(int p, int len, ll x) {
    Node &o = t[p];
    o.sum += x * (ll)len;
    o.mx += x;
    if (o.mx2 > -INF) o.mx2 += x;
    o.mn += x;
    if (o.mn2 < INF) o.mn2 += x;
    o.add += x;
}

// cap the maximum values at x (requires mx2 < x < mx)
void applyCmin(int p, ll x) {
    Node &o = t[p];
    if (x >= o.mx) return;
    o.sum -= (o.mx - x) * (ll)o.cmx;
    if (o.mn == o.mx) {
        o.mn = x;
    } else if (o.mn2 == o.mx) {
        o.mn2 = x;
    }
    o.mx = x;
}

// raise the minimum values to x (requires mn < x < mn2)
void applyCmax(int p, ll x) {
    Node &o = t[p];
    if (x <= o.mn) return;
    o.sum += (x - o.mn) * (ll)o.cmn;
    if (o.mx == o.mn) {
        o.mx = x;
    } else if (o.mx2 == o.mn) {
        o.mx2 = x;
    }
    o.mn = x;
}

void push(int p, int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    int lc = p * 2, rc = p * 2 + 1;
    if (t[p].add != 0) {
        applyAdd(lc, mid - l + 1, t[p].add);
        applyAdd(rc, r - mid, t[p].add);
        t[p].add = 0;
    }
    if (t[lc].mx > t[p].mx) applyCmin(lc, t[p].mx);
    if (t[rc].mx > t[p].mx) applyCmin(rc, t[p].mx);
    if (t[lc].mn < t[p].mn) applyCmax(lc, t[p].mn);
    if (t[rc].mn < t[p].mn) applyCmax(rc, t[p].mn);
}

void build(int p, int l, int r) {
    t[p].add = 0;
    if (l == r) {
        t[p].sum = t[p].mx = t[p].mn = a[l];
        t[p].mx2 = -INF; t[p].mn2 = INF;
        t[p].cmx = t[p].cmn = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    pull(p);
}

void updAdd(int p, int l, int r, int ql, int qr, ll x) {
    if (ql > r || qr < l) return;
    if (ql <= l && r <= qr) { applyAdd(p, r - l + 1, x); return; }
    push(p, l, r);
    int mid = (l + r) / 2;
    updAdd(p * 2, l, mid, ql, qr, x);
    updAdd(p * 2 + 1, mid + 1, r, ql, qr, x);
    pull(p);
}

void updCmin(int p, int l, int r, int ql, int qr, ll x) {
    if (ql > r || qr < l || x >= t[p].mx) return;
    if (ql <= l && r <= qr && x > t[p].mx2) { applyCmin(p, x); return; }
    push(p, l, r);
    int mid = (l + r) / 2;
    updCmin(p * 2, l, mid, ql, qr, x);
    updCmin(p * 2 + 1, mid + 1, r, ql, qr, x);
    pull(p);
}

void updCmax(int p, int l, int r, int ql, int qr, ll x) {
    if (ql > r || qr < l || x <= t[p].mn) return;
    if (ql <= l && r <= qr && x < t[p].mn2) { applyCmax(p, x); return; }
    push(p, l, r);
    int mid = (l + r) / 2;
    updCmax(p * 2, l, mid, ql, qr, x);
    updCmax(p * 2 + 1, mid + 1, r, ql, qr, x);
    pull(p);
}

ll qSum(int p, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return 0;
    if (ql <= l && r <= qr) return t[p].sum;
    push(p, l, r);
    int mid = (l + r) / 2;
    return qSum(p * 2, l, mid, ql, qr) + qSum(p * 2 + 1, mid + 1, r, ql, qr);
}
ll qMax(int p, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return -INF;
    if (ql <= l && r <= qr) return t[p].mx;
    push(p, l, r);
    int mid = (l + r) / 2;
    return max(qMax(p * 2, l, mid, ql, qr), qMax(p * 2 + 1, mid + 1, r, ql, qr));
}
ll qMin(int p, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return INF;
    if (ql <= l && r <= qr) return t[p].mn;
    push(p, l, r);
    int mid = (l + r) / 2;
    return min(qMin(p * 2, l, mid, ql, qr), qMin(p * 2 + 1, mid + 1, r, ql, qr));
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    t.resize(4 * n + 5);
    build(1, 1, n);
    if (scanf("%d", &m) != 1) return 0;
    while (m--) {
        int op, l, r; ll x;
        scanf("%d %d %d", &op, &l, &r);
        if (op == 1) { scanf("%lld", &x); updAdd(1, 1, n, l, r, x); }
        else if (op == 2) { scanf("%lld", &x); updCmax(1, 1, n, l, r, x); }
        else if (op == 3) { scanf("%lld", &x); updCmin(1, 1, n, l, r, x); }
        else if (op == 4) printf("%lld\n", qSum(1, 1, n, l, r));
        else if (op == 5) printf("%lld\n", qMax(1, 1, n, l, r));
        else printf("%lld\n", qMin(1, 1, n, l, r));
    }
    return 0;
}
// Segment tree beats: range add/chmax/chmin/sum/max/min, O((n+m) log n) amortized
